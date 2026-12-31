#include "front/allocation.hpp"
#include "front/c_linkage.hpp"
#include "front/calling.hpp"
#include "front/diagnostic.hpp"
#include "front/immediate.hpp"
#include "front/layout.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/reflection.hpp"
#include "front/temporary.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
namespace {
// Preserve the complete object of a subobject binding, including its
// destructor. The reference itself still addresses the selected part.
struct StaticTemporary {
  Expr init = nullptr;
  ProjectionPath projection;

  Expr bind(Context &ctx, Expr object) const {
    for (auto it = projection.rbegin(); it != projection.rend(); ++it) {
      auto copy = &ctx.nodes.emplace_back(*it->first);
      copy->children[it->second] = object;
      object = copy;
    }
    return object;
  }

  bool same_projection(const StaticTemporary &other) const {
    if (!init || !other.init || init->type != other.init->type ||
        projection.size() != other.projection.size())
      return false;
    // Only factor projections whose evaluation has no other operands.
    // In particular each arm can have its own subscript side effects.
    for (size_t i = 0; i < projection.size(); ++i) {
      auto a = projection[i].first, b = other.projection[i].first;
      if ((a->kind != N::Field && a->kind != N::Cast) || a->kind != b->kind ||
          a->type != b->type || a->var != b->var || a->bits != b->bits ||
          a->text != b->text)
        return false;
    }
    return true;
  }
};

StaticTemporary static_temporary(Context &ctx, Expr e, bool required) {
  StaticTemporary result;
  while (auto source = projected_object(e, &result.projection))
    e = source;
  if (!e)
    return {};
  // Do not give the owner a separate initialization guard when evaluating
  // another operand of the projection can fail or have side effects.
  for (auto [part, index] : result.projection)
    if ((part->kind == N::Binary || part->kind == N::MemberAccess) &&
        part->children.size() == 2 &&
        !try_constant(ctx, part->arg(1 - index), false))
      return {};
  if (e->kind == N::Construct || e->kind == N::Init ||
      ((e->kind == N::Call || e->kind == N::Indirect) && !e->lvalue &&
       !e->xvalue && e->type->object())) {
    result.init = e;
    return result;
  }
  StaticTemporary part;
  if (e->kind == N::Binary && e->text == ",") {
    part = static_temporary(ctx, e->arg(1), required);
    if (!part.init || !part.init->type->indirect_value())
      return {};
    // Sequence the left operand before constructing the owner.
    part.init = ctx.make(N::Binary, e->loc, part.init->type,
                         {e->arg(), part.init}, ",");
  } else if (e->kind == N::Conditional && (e->xvalue || e->lvalue)) {
    auto condition = e->arg();
    auto selected = required || condition->kind == N::Literal
                        ? try_constant(ctx, condition, false)
                        : std::nullopt;
    if (selected && selected->address.empty()) {
      part = static_temporary(ctx, e->arg(selected->bits ? 1 : 2), required);
      if (!part.init)
        return {};
    } else {
      part = static_temporary(ctx, e->arg(1), required);
      auto other = static_temporary(ctx, e->arg(2), required);
      if (!part.same_projection(other) || !part.init->type->indirect_value())
        return {};
      part.init = ctx.make(N::Conditional, e->loc, part.init->type,
                           {condition, part.init, other.init});
    }
  } else {
    return {};
  }
  result.init = part.init;
  result.projection.insert(result.projection.end(), part.projection.begin(),
                           part.projection.end());
  return result;
}

// Materialize permanent objects before exporting a constant aggregate
// image. Its reference fields and initializer_list pointers must refer
// to symbols, never to allocations in the trial evaluator. Rebuild only
// the changed path because default member initializers can be shared.
template <class Store>
Expr prepare_static(Context &ctx, Expr e, bool bound, bool required,
                    const Store &save) {
  if (!e)
    return e;
  if (bound) {
    auto object = static_temporary(ctx, e, required);
    if (!object.init)
      return e;
    auto init = required ? prepare_static(ctx, object.init, false, true, save)
                         : object.init;
    return object.bind(ctx, save(init, nullptr));
  }
  bool list = e->kind == N::Init && e->text == "initializer_list" &&
              !e->children.empty();
  if (!list && (!required || !e->type || !e->type->aggregate()))
    return e;
  auto result = e;
  if (required) {
    auto child = [&](size_t index, bool ref) {
      auto init = prepare_static(ctx, e->arg(index), ref, true, save);
      if (init == e->arg(index))
        return;
      if (result == e)
        result = &ctx.nodes.emplace_back(*e);
      result->children[index] = init;
    };
    if (e->kind == N::Conditional && !e->lvalue && !e->xvalue) {
      if (auto c = try_constant(ctx, e->arg(), false); c && c->address.empty())
        child(c->bits ? 1 : 2, false);
    } else if (e->kind == N::Binary && e->text == ",")
      child(1, false);
    else
      binding_elements(e, child);
  }
  if (!list)
    return result;
  auto array = ctx.types.array(initializer_list_element(e->type),
                               int(e->children.size()), e->loc);
  return save(ctx.make(N::Init, e->loc, array, result->children), e->type);
}

DllStorage member_dll(Record *owner, DllStorage dll, const Loc &loc) {
  if (!owner || owner->dll == DllStorage::None)
    return dll;
  if (dll != DllStorage::None)
    fail(loc, "member of a DLL class cannot specify DLL linkage",
         "E.windows.dll");
  return owner->dll;
}
} // namespace
void Parser::translation_unit() {
  if (definitions)
    for (auto &token : tokens)
      if (!token.library_body && token.is("<") && !token.template_site)
        token.template_site = ++ctx.template_sites;
  if (std::ranges::any_of(tokens, [](const Token &t) {
        return t.is("new") || t.is("delete") || t.is("co_return") ||
               t.is("co_await") || t.is("co_yield");
      }))
    declare_storage(ctx);
  while (!done())
    item();
}
void Parser::namespace_decl(bool inlined) {
  auto loc = need("namespace").loc;
  attributes();
  auto prev = ns;
  // An original namespace definition introduces each component,
  // without looking up an outer namespace of the same spelling.
  string name = "__anonymous";
  vector<std::pair<string, bool>> components;
  if (!is("{"))
    name = identifier().text;
  components.emplace_back(name, inlined);
  while (take("::")) {
    if (inlined)
      diagnostic(loc, "inline in a nested namespace definition must follow ::",
                 "E.namespace.inline");
    bool nested_inline = take("inline");
    components.emplace_back(identifier().text, nested_inline);
  }
  auto non_namespace = [&](const string &path) {
    return ctx.names.contains(path) || ctx.globals.contains(path) ||
           ctx.overloads.contains(path) || ctx.generic.contains(path);
  };
  if (take("=")) {
    if (inlined || components.size() != 1 || name == "__anonymous")
      diagnostic(loc, "invalid namespace alias name", "E.namespace.alias");
    std::optional<string> target;
    string target_name;
    if (is("[:")) {
      auto sloc = peek().loc;
      auto sid = splice();
      auto &r = reflections(ctx).get(sid, sloc);
      if (r.kind != Entity::Namespace)
        diagnostic(sloc, "splice does not designate a namespace",
                   "E.namespace.target");
      if (take("::")) {
        target_name = qualified_id(false, nullptr, nullptr, nullptr, 0,
                                   r.name.empty() ? "::" : "::" + r.name);
        target = namespace_target(target_name, loc);
      } else {
        target_name = r.name;
        target = r.name;
      }
    } else {
      target_name = qualified_id();
      target = namespace_target(target_name, loc);
    }
    if (!target)
      diagnostic(loc, "unknown namespace '" + target_name + "'",
                 "E.namespace.target");
    need(";");
    auto qualified = fn ? name : qualify(name);
    auto &aliases =
        fn ? scopes.back().namespace_alias.write() : ctx.namespace_alias;
    auto conflicts = [&](const string &path) {
      auto it = aliases.find(path);
      if (it != aliases.end() && it->second != *target &&
          header_namespace(*target) != it->second &&
          header_namespace(it->second) != *target)
        return true;
      return fn ? (scopes.back().names.contains(path) ||
                   scopes.back().has_value(path))
                : (ctx.namespaces.contains(path) ||
                   ctx.unbound_class_templates.contains(path) ||
                   non_namespace(path));
    };
    auto prior = prior_header_name(qualified);
    if (conflicts(qualified) || (!prior.empty() && conflicts(prior)))
      diagnostic(loc, "conflicting namespace alias '" + name + "'",
                 "E.namespace.conflict");
    aliases[qualified] = *target;
    if (!fn) {
      ctx.declarations.bind(ctx.declarations.spaces, qualified, loc);
      if (ctx.modules && !module_scope)
        ctx.modules->record_origin(qualified, tokens[pos - 1]);
    }
    if (ctx.opt.dialect.year >= 26) {
      auto &store = reflections(ctx);
      if (fn)
        scopes.back().alias_reflections.write().try_emplace(
            name, store.local_alias(name, store.space(*target), loc, fn));
      else
        store.locations.try_emplace(qualified, loc);
    }
    if (exporting && !fn && module_scope)
      module_scope->binding(qualified).namespace_alias = *target;
    return;
  }
  if (fn)
    diagnostic(loc, "a namespace definition requires namespace scope",
               "E.namespace.scope");
  if (exporting && name == "__anonymous")
    diagnostic(loc, "an unnamed namespace cannot be exported",
               "E.module.export");
  for (auto &[component, is_inline] : components) {
    auto qualified = qualify(component);
    if (component == "__anonymous" && module_scope &&
        !module_scope->local_suffix.empty()) {
      qualified += module_scope->local_suffix;
      module_scope->unnamed.insert(qualified);
    }
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(qualified, loc);
    auto prior = prior_header_name(qualified);
    if (ctx.namespace_alias.contains(qualified) ||
        (!prior.empty() && ctx.namespace_alias.contains(prior)))
      diagnostic(loc, "cannot reopen a namespace alias",
                 "E.namespace.conflict");
    // A friend introduced this class template without binding its name
    // for lookup. Diagnose the redeclaration before the general namespace
    // check, including a declaration reachable through a header unit.
    if (ctx.unbound_class_templates.contains(qualified) ||
        (!prior.empty() && ctx.unbound_class_templates.contains(prior)))
      diagnostic(loc,
                 "namespace conflicts with friend class template '" +
                     component + "'",
                 "E.template.redecl");
    if (non_namespace(qualified) || (!prior.empty() && non_namespace(prior)))
      diagnostic(loc,
                 "namespace conflicts with prior declaration of '" + component +
                     "'",
                 "E.namespace.conflict");
    auto &nested = ctx.inline_namespaces;
    if (is_inline) {
      auto &children = nested[ns];
      if (!ctx.namespaces.contains(qualified))
        children.push_back(qualified);
      else if (std::ranges::find(children, qualified) == children.end())
        diagnostic(loc, "namespace was not originally inline",
                   "E.namespace.inline");
    }
    if (component == "__anonymous" && !ctx.namespaces.contains(qualified))
      ctx.namespace_uses[ns].push_back(qualified);
    ns = qualified;
    ctx.namespaces.insert(ns);
    ctx.declarations.bind(ctx.declarations.spaces, ns, loc);
    publish(ns);
    if (is_inline && exporting && module_scope)
      module_scope->binding(ns).is_inline = true;
  }
  if (!annotations.empty()) {
    auto &store = reflections(ctx);
    store.annotate(store.space(ns), std::exchange(annotations, {}));
  }
  need("{");
  push();
  while (!take("}"))
    item();
  leave();
  ns = prev;
  (void)loc;
}
void Parser::declare_alias(const string &name, Ty t, Loc loc,
                           const Args &values) {
  bool local = block_scope();
  bool new_name = local ? !scopes.back().names.contains(name)
                        : !ctx.names.contains(qualify(name));
  if (local && (scopes.back().has_value(name) ||
                scopes.back().namespace_alias.contains(name)))
    diagnostic(loc, "conflicting type alias '" + name + "'",
               "E.decl.redefinition");
  alias(name, t, loc);
  if (local)
    scopes.back().type_aliases.write().try_emplace(name, new_name);
  else if (new_name && (t->object() || t->k == K::Enum))
    ctx.declarations.type_aliases.insert(qualify(name));
  if (!local && !owner && ctx.modules)
    ctx.modules->type_aliases.insert(qualify(name));
  if (ctx.opt.dialect.year < 26 || (!local && values.empty()))
    return;
  auto &store = reflections(ctx);
  auto id = local ? store.local_alias(name, store.type(t), loc, fn)
                  : store.alias(qualify(name), t, loc);
  if (local)
    id = scopes.back()
             .alias_reflections.write()
             .try_emplace(name, id)
             .first->second;
  if (!values.empty())
    store.annotate(id, values);
}
// [expr.reflect] Keep the lookup step that introduced a declaration
// separate from the identity of the entity it names.
void Parser::note_using(const string &id) {
  if (ctx.opt.dialect.year < 26)
    return;
  if (block_scope()) {
    scopes.back().using_names.write().insert(id);
    return;
  }
  auto path = qualify(id);
  ctx.declarations.using_names.insert(path);
  if (module_scope && exporting && !owner && !fn)
    module_scope->binding(path).from_using = true;
}
void Parser::import_enumerator(Variable *member, const Loc &loc) {
  bool local = block_scope();
  auto &table = local ? scopes.back().vars.write() : ctx.globals;
  auto id = local ? member->name : qualify(member->name);
  auto [it, inserted] = table.emplace(id, member);
  if (!inserted && it->second != member)
    diagnostic(loc, "conflicting using enum declaration", "E.enum.conflict");
  if (inserted && !local && owner)
    ctx.declarations.member_enumerators.emplace(
        id, std::pair{owner, member_access});
  note_using(member->name);
  if (!local)
    publish(id, nullptr, member);
}

// [temp.constr.atomic] Lookup uses expanded declarations. Reconstruct
// mappings between the original delimiters, including an empty pack,
// before ordering two members. Each alias declarator has its own span.
std::span<const Token> Parser::member_pattern(size_t first, size_t last) const {
  if (packed_class && first && last < tokens.size()) {
    auto begin = tokens[first - 1].class_position;
    auto end = tokens[last].class_position;
    if (begin && begin < end && end <= packed_class->body.size())
      return std::span(packed_class->body).subspan(begin, end - begin - 1);
  }
  return std::span(tokens).subspan(first, last - first);
}

void Parser::using_decl() {
  auto loc = need("using").loc;
  auto require_external = [&](const auto &entity) {
    if (exporting && module_scope && !owner && !fn &&
        name_linkage(ctx, entity) != NameLinkage::External)
      diagnostic(loc,
                 "an exported using-declaration must name an entity "
                 "with external linkage or a type alias",
                 "E.module.linkage");
  };
  if (take("enum")) {
    Ty type = nullptr;
    if (is("[:") || ((is("typename") || is("template")) && is("[:", 1)) ||
        (is("typename") && is("template", 1) && is("[:", 2))) {
      auto sloc = peek().loc;
      bool had_typename = take("typename");
      bool had_template = take("template");
      auto sid = splice();
      auto &r = reflections(ctx).get(sid, sloc);
      if (r.kind == Entity::Template &&
          (r.pattern->record || r.pattern->alias)) {
        if (!is("<"))
          diagnostic(sloc, "splice does not designate a type", "E.splice.type");
        type = template_type("::" + r.name, sloc);
      } else if (r.represents_type()) {
        if (had_template)
          diagnostic(sloc, "template splice requires a template",
                     "E.splice.template");
        type = r.type;
      } else if (r.kind == Entity::Namespace && !had_typename &&
                 !had_template && is("::")) {
        type = nullptr;
      } else {
        diagnostic(sloc, "splice does not designate a type", "E.splice.type");
      }
      if (take("::")) {
        string prefix = type ? "::" + type->plain->name
                             : (r.name.empty() ? "::" : "::" + r.name);
        auto name = qualified_id(false, nullptr, nullptr, nullptr, 0, prefix);
        type = lookup_type(name, false, nullptr, LookupKind::TypeOnly);
        if (type)
          require_type_access(name, loc);
      }
    } else {
      auto name = qualified_id();
      type = lookup_type(name, false, nullptr, LookupKind::TypeOnly);
      if (type)
        require_type_access(name, loc);
    }
    if (!type || type->k != K::Enum || !ctx.enumerators.contains(type->plain))
      diagnostic(loc, "using enum requires a defined enumeration",
                 "E.enum.using");
    if (!ctx.enumerators.at(type->plain).empty())
      require_external(type->plain);
    for (auto member : ctx.enumerators.at(type->plain))
      import_enumerator(member, loc);
    if (owner && !fn &&
        std::ranges::none_of(owner->using_enums, [&](const auto &e) {
          return e.type == type->plain;
        }))
      owner->using_enums.push_back({type->plain, loc, member_access});
    if (module_scope && !fn && !owner)
      module_scope->using_enums.push_back(
          {ns, type->plain->name, loc, exporting});
  } else if (take("namespace")) {
    std::optional<string> target;
    string name;
    if (is("[:")) {
      auto sloc = peek().loc;
      auto sid = splice();
      auto &r = reflections(ctx).get(sid, sloc);
      if (r.kind != Entity::Namespace)
        diagnostic(sloc, "splice does not designate a namespace",
                   "E.namespace.target");
      if (take("::")) {
        name = qualified_id(false, nullptr, nullptr, nullptr, 0,
                            r.name.empty() ? "::" : "::" + r.name);
        target = namespace_target(name, loc);
      } else {
        name = r.name;
        target = r.name;
      }
    } else {
      name = qualified_id();
      target = namespace_target(name, loc);
    }
    if (!target)
      diagnostic(loc, "unknown namespace '" + name + "'", "E.namespace.target");
    if (!target->empty()) {
      auto &used = fn ? scopes.back().using_ns : ctx.namespace_uses[ns];
      if (std::ranges::find(used, *target) == used.end())
        used.push_back(*target);
      if (!fn) {
        auto &bindings = ctx.declarations.directives[ns];
        ctx.declarations.bind(bindings, *target, loc);
        if (ctx.modules && !module_scope)
          ctx.modules->record_origin(ns, tokens[pos - 1],
                                     bindings.at(*target).epoch);
      }
      if (module_scope && !fn && !owner)
        module_scope->using_directives.push_back({ns, *target, loc});
    }
  } else {
    bool member = owner && !block_scope();
    bool first = true;
    do {
      bool type_only = take("typename");
      Qualifier qualifier;
      auto name = qualified_id(true, nullptr, nullptr, &qualifier);
      attributes();
      if (first && take("=")) {
        auto values = std::exchange(annotations, {});
        auto start = pos;
        auto t = type_id(true, SpecifierUse::Alias);
        declare_alias(name, t, loc, values);
        if (block_scope() && definition_epoch() &&
            !fixed_type_tokens(start, pos))
          scopes.back().dependent_aliases.push_back(name);
        if (member && template_depth) {
          auto pattern = member_pattern(start, pos);
          ctx.declarations.member_patterns[owner].push_back(
              {name, Tokens(pattern.begin(), pattern.end())});
        }
        break;
      }
      first = false;
      bool record_using = module_scope && !fn && !owner && !member;
      if (member &&
          ((!type_only && inherit_constructors(name, qualifier, loc)) ||
           import_member(qualifier.type, name, loc, type_only)))
        continue;
      bool via_alias = false;
      if (auto t = member ? nullptr
                          : lookup_type(name, false, nullptr,
                                        LookupKind::Ordinary, &via_alias)) {
        require_type_access(name, loc);
        string resolved_target;
        if (ctx.modules && !fn && !owner && !member) {
          for (auto &p : ordinary_paths(name, &loc))
            if (ctx.names.contains(p)) {
              resolved_target = p;
              break;
            }
          if (resolved_target.empty())
            resolved_target = t->name;
          auto &m = *ctx.modules;
          auto source = m.type_declarations.find(resolved_target);
          if (m.type_aliases.contains(source == m.type_declarations.end()
                                          ? resolved_target
                                          : source->second))
            m.type_aliases.insert(qualify(unqualified(name)));
          else
            require_external(t);
        }
        auto id = unqualified(name);
        bool typedef_name = via_alias || (!t->object() && t->k != K::Enum);
        if (block_scope() && ((typedef_name && scopes.back().has_value(id)) ||
                              scopes.back().namespace_alias.contains(id)))
          diagnostic(loc, "conflicting using declaration for '" + id + "'",
                     "E.decl.redefinition");
        alias(id, t, loc);
        if (block_scope()) {
          if (typedef_name)
            scopes.back().type_aliases.write().try_emplace(id, true);
        } else if (via_alias)
          ctx.declarations.type_aliases.insert(qualify(id));
        else
          ctx.declarations.type_aliases.erase(qualify(id));
        if (record_using) {
          if (resolved_target.starts_with(module_scope->prefix + "::"))
            module_scope->using_decls.push_back({qualify(unqualified(name)),
                                                 resolved_target, "type", loc,
                                                 exporting});
          else
            module_scope->unsupported_using = loc;
        }
      } else if (auto v = lookup(name, &loc,
                                 qualifier.type && qualifier.type->object()
                                     ? qualifier.type->record
                                     : nullptr)) {
        require_access(*v, loc);
        if (v->storage == Storage::Enumerator)
          require_external(v->type->plain);
        else
          require_external(*v);
        // A namespace binding must survive delayed parsing and template
        // instantiation. Keep the original object and its linkage.
        auto id = unqualified(name);
        if (block_scope() &&
            (scopes.back().has_alias(id) || scopes.back().has_function(id)))
          diagnostic(loc, "conflicting using declaration for '" + id + "'",
                     "E.decl.redefinition");
        auto &table = fn ? scopes.back().vars.write() : ctx.globals;
        if (!fn)
          id = qualify(id);
        auto [it, inserted] = table.emplace(id, v);
        if (!inserted && !same_entity(it->second, v))
          diagnostic(loc, "conflicting using declaration for '" + id + "'",
                     "E.decl.redefinition");
        if (!fn)
          publish(id, nullptr, v);
        if (record_using) {
          bool is_enum = v->storage == Storage::Enumerator;
          string target =
              is_enum ? v->type->plain->name + "::" + v->name : v->name;
          if (target.starts_with(module_scope->prefix + "::"))
            module_scope->using_decls.push_back(
                {id, target, is_enum ? "enumerator" : "object", loc,
                 exporting});
          else
            module_scope->unsupported_using = loc;
        }
      } else {
        auto id = unqualified(name);
        bool found = false;
        for (auto &path : function_paths(name)) {
          auto set = visible_functions(path);
          if (set.empty() && !visible_template(path))
            continue;
          if (fn) {
            if (block_scope() && (scopes.back().has_alias(id) ||
                                  scopes.back().vars.contains(id)))
              diagnostic(loc, "conflicting using declaration for '" + id + "'",
                         "E.decl.redefinition");
            scopes.back().using_functions[id].push_back(path);
          } else {
            auto add = [&](auto &sequence, auto items) {
              for (auto item : items) {
                require_external(*item);
                if (std::ranges::find(sequence, item) == sequence.end()) {
                  sequence.push_back(item);
                  ctx.declarations.introduce(qualify(id),
                                             item->first_declaration, loc);
                }
              }
            };
            if (!set.empty()) {
              add(ctx.overloads[qualify(id)], set);
              for (auto f : set) {
                publish(qualify(id), nullptr, nullptr, f);
                if (record_using) {
                  if (f->name.starts_with(module_scope->prefix + "::"))
                    module_scope->using_decls.push_back(
                        {qualify(id), f->name, "function", loc, exporting,
                         f->first_declaration});
                  else
                    module_scope->unsupported_using = loc;
                }
              }
            }
            if (visible_template(path)) {
              add(ctx.generic[qualify(id)], ctx.generic.at(path));
              for (auto def : ctx.generic.at(path)) {
                publish(qualify(id), nullptr, nullptr, nullptr, def);
                if (record_using) {
                  if (def->name.starts_with(module_scope->prefix + "::"))
                    module_scope->using_decls.push_back(
                        {qualify(id), def->name, "template", loc, exporting,
                         def->first_declaration});
                  else
                    module_scope->unsupported_using = loc;
                }
              }
            }
          }
          found = true;
        }
        if (!found)
          diagnostic(loc, "unknown name in using declaration '" + name + "'");
      }
      note_using(unqualified(name));
    } while (take(","));
  }
  need(";");
}
string Parser::unevaluated_string() {
  if (peek().kind != Kind::String)
    diagnostic(peek().loc, "expected a string literal", "E.string.unevaluated");
  string result;
  while (peek().kind == Kind::String) {
    auto token = pop();
    auto text = decode(token, ctx.opt.dialect);
    if (!text.suffix.empty())
      diagnostic(token.loc, "unexpected literal suffix",
                 "E.string.unevaluated");
    if (ctx.opt.dialect.year >= 26 &&
        (!text.prefix.empty() || text.numeric_escape))
      diagnostic(
          token.loc,
          "unevaluated string with an encoding prefix or a numeric escape",
          "E.string.unevaluated");
    result += text.bytes;
  }
  return result;
}

void Parser::parse_static_assert() {
  auto start = need("static_assert");
  need("(");
  auto cond = boolean(expression(2));
  bool passed = constant(ctx, cond);
  string reason;
  if (take(",")) {
    size_t strings = 0;
    while (peek(strings).kind == Kind::String &&
           decode(peek(strings), ctx.opt.dialect).suffix.empty())
      ++strings;
    if (ctx.opt.dialect.year < 26 || (strings && is(")", strings)))
      reason = unevaluated_string();
    else {
      // A successful assertion still checks both member calls and their
      // implicit conversions. Its message is an unevaluated operand.
      unevaluated += passed;
      auto loc = peek().loc;
      auto message = expression(2);
      auto access = [&](string name) {
        auto method = member(message, std::move(name), loc, false, false);
        return call(method, {}, loc);
      };
      auto size = access("size");
      auto count = passed ? convert(size, ty.size_type())
                          : initialize(ty.size_type(), size, true);
      auto data =
          convert(access("data"), ty.ptr(ty.qualify(ty[K::Char], true)));
      unevaluated -= passed;
      if (!passed)
        reason = constant_message(ctx, data, constant(ctx, count));
    }
  }
  need(")");
  need(";");
  if (!passed)
    diagnostic(start.loc,
               "static assertion failed" +
                   (reason.empty() ? "" : ": " + diagnostic_text(reason)),
               "E.static_assert");
}
// [class.bit] Width in excess of the underlying type contributes
// padding. The layout code places it separately from the value bits.
void Parser::set_bit_field_width(Variable &field, Expr width) {
  if (!field.type->integral() && field.type->k != K::Enum)
    diagnostic(field.loc, "bit-field requires an integral or enumeration type",
               "E.bitfield.type");
  if (!width->type || (!width->type->integral() &&
                       !(width->type->k == K::Enum && !width->type->scoped)))
    diagnostic(width->loc, "bit-field width must be integral",
               "E.bitfield.width");
  auto n = constant(ctx, width);
  if (n > INT_MAX || (!n && !field.name.empty()))
    diagnostic(width->loc, "invalid bit-field width", "E.bitfield.width");
  field.bit_width = int(n);
}

void Parser::item(bool direct_linkage) {
  Depth guard(*this);
  DeclarationAttributes prefix;
  attributes(&prefix);
  if (is(";") || is("export") || is("namespace") ||
      (is("inline") && is("namespace", 1)) || is("using") ||
      is("static_assert") || is("template") ||
      (is("consteval") && is("{", 1)) ||
      (is("extern") && peek(1).kind == Kind::String))
    prefix.check();
  if (is("consteval") && is("{", 1)) {
    immediate_block();
    return;
  }
  if (take(";"))
    return;
  // [module.interface], [dcl.link] A single name-declaration cannot
  // be an explicit instantiation. A declaration-seq in braces can.
  auto require_name_declaration = [&] {
    if ((is("template") && !is("<", 1)) || (is("extern") && is("template", 1)))
      diagnostic(peek().loc,
                 "explicit instantiation requires a declaration sequence here",
                 "E.template.instantiation");
  };
  if (is("export")) {
    auto start = pop().loc;
    if (exporting || !module_scope || !module_scope->interface ||
        module_scope->private_fragment || ns.contains("__anonymous"))
      diagnostic(start, "export requires namespace scope in a module interface",
                 "E.module.export");
    exporting = true;
    if (take("{")) {
      while (!take("}"))
        item();
    } else {
      require_name_declaration();
      item();
    }
    exporting = false;
    return;
  }
  if (is("namespace") || (is("inline") && is("namespace", 1))) {
    namespace_decl(take("inline"));
    return;
  }
  if (is("using")) {
    using_decl();
    return;
  }
  if (is("static_assert")) {
    parse_static_assert();
    return;
  }
  if (is("template") || (is("extern") && is("template", 1))) {
    prefix.check();
    template_decl(take("extern"));
    return;
  }
  if (is("extern") && peek(1).kind == Kind::String) {
    pop();
    auto language = pop();
    if (!language.is("\"C\"") && !language.is("\"C++\""))
      diagnostic(language.loc, "unknown language linkage");
    bool old = c_link, enclosing = linkage_spec;
    linkage_spec = true;
    c_link = language.is("\"C\"");
    if (take("{")) {
      while (!take("}"))
        item();
    } else {
      require_name_declaration();
      item(true);
    }
    c_link = old;
    linkage_spec = enclosing;
    return;
  }
  if ((is("module") || is("import")) && !lookup_type(peek().text))
    diagnostic(peek().loc, "module directive requires global namespace scope",
               "E.module.scope");
  if (!owner) {
    Spec spec;
    spec.attrs = prefix;
    if (qualified_special_member(std::move(spec), pos))
      return;
  }
  if (((peek().id() && is("(", 1)) || is("explicit")) && deduction_guide()) {
    prefix.check();
    return;
  }
  declaration(true, false, false, std::move(prefix), direct_linkage);
}
// Qualified constructors, destructors and conversion functions have no
// leading return type. Resolve the qualifier before entering parameter
// scope, for both out-of-class definitions and friend declarations.
bool Parser::qualified_special_member(Spec spec, size_t start) {
  auto initial = pos;
  while (is("constexpr") || is("consteval") || is("inline") ||
         special_member_declspec()) {
    if (special_member_declspec()) {
      windows_declspec(spec);
      continue;
    }
    auto token = pop();
    spec.inline_decl |= token.is("inline");
    spec.constant |= token.is("constexpr");
    spec.immediate |= token.is("consteval");
  }
  // Find the terminal qualifier without instantiating a return type
  // in an ordinary declaration. A specialization such as A<int>::A
  // uses the injected name, without repeating the template arguments.
  // A built-in return type before a global qualifier belongs to an
  // ordinary declaration, as in friend int ::f().
  for (size_t i = size_t(is("::")); peek(i).id() && !keyword(peek(i).text);) {
    auto sep = is("<", i + 1)    ? following_scope(i + 1)
               : is("::", i + 1) ? i + 1
                                 : 0;
    if (!sep)
      break;
    bool dtor = is("~", sep + 1);
    bool conversion =
        is("operator", sep + 1) &&
        (peek(sep + 2).id() || is("::", sep + 2) || is("[:", sep + 2));
    const auto qualifier_begin = pos;
    if (!conversion &&
        !(is("(", sep + 2 + dtor) && peek(sep + 1 + dtor).id())) {
      i = sep + 1;
      continue;
    }
    auto loc = peek().loc;
    auto qualifier = qualified_id(false, nullptr, nullptr, nullptr, pos + sep,
                                  {}, IdContext::Declarator);
    need("::");
    auto scope = lookup_type(qualifier, false, nullptr, LookupKind::TypeOnly);
    // A typedef-name can qualify a constructor, but the final name
    // must be the injected class name. A different terminal identifier
    // can also start a parenthesized declarator after a return type.
    if (!conversion && !dtor) {
      if (!scope || !scope->object())
        break;
      auto injected = unqualified(scope->plain->name);
      if (!is(injected.substr(0, injected.find('<'))) && !is(injected)) {
        if (is(tokens[qualifier_begin + i].text))
          diagnostic(peek().loc, "expected the injected class name",
                     "E.member.definition");
        break;
      }
    }
    if (scope && scope->object())
      complete_class(scope, loc);
    if (!scope || !scope->object() || !scope->record->complete)
      diagnostic(loc, "expected a complete class", "E.member.definition");
    if (!spec.friend_decl && specialization.empty() &&
        !encloses_namespace(scope->plain->name))
      diagnostic(loc, "definition outside an enclosing namespace",
                 "E.member.definition");
    if (spec.friend_decl &&
        (spec.is_virtual || spec.explicit_ctor || spec.dll != DllStorage::None))
      diagnostic(loc, "invalid specifier on a qualified friend",
                 "E.friend.function");
    owner = scope->record;
    if (conversion)
      conversion_declaration(spec, start);
    else {
      if (dtor) {
        need("~");
        auto name = unqualified(scope->plain->name);
        if (!is(name.substr(0, name.find('<'))) && !is(name) &&
            !is(tokens[qualifier_begin + i].text))
          diagnostic(peek().loc, "destructor name does not match the class",
                     "E.member.definition");
      }
      pop();
      need("(");
      auto name =
          owner->name + (dtor ? "::~" : "::") + unqualified(owner->name);
      Declarator d{ty[K::Void], name, loc};
      d.params = parameters(d.variadic);
      if (dtor || !abbreviated_declaration(d, spec, start))
        function(d, spec, !dtor, dtor);
    }
    owner = nullptr;
    return true;
  }
  pos = initial;
  return false;
}
bool Parser::abbreviated_declaration(const Declarator &d, const Spec &spec,
                                     size_t start) {
  if (!d.abbreviated())
    return false;

  // [dcl.fct] The invented template parameters belong to an ordinary
  // function template. Replay its declaration in the same scope as a
  // written template-head, including for friends and qualified members.
  auto previous = owner;
  auto enclosing = friend_class;
  if (spec.friend_decl)
    owner = std::exchange(friend_class, nullptr);
  else if (owner && owner->complete)
    owner = nullptr;
  auto attrs = spec.attrs;
  if (d.attrs.no_return)
    attrs.no_return = d.attrs.no_return;
  pos = start;
  template_decl(false, attrs);
  owner = previous;
  friend_class = enclosing;
  return true;
}
namespace {
void check_default_order(const Vars &params, const Vars &written) {
  // [dcl.fct.default] A previous declaration in this scope may have
  // supplied the trailing defaults. Check only after merging the lists.
  bool defaults = false;
  // Report a missing argument on this declarator, even when the merged
  // parameter object belongs to a declaration in another unit.
  for (size_t i = 0; i < params.size(); ++i) {
    if (params[i]->has_initializer())
      defaults = true;
    else if (defaults)
      fail(written[i]->loc,
           "missing default argument after parameter with default",
           "E.param.default");
  }
}
} // namespace

Expr Parser::declaration(bool global, bool field, bool decision,
                         DeclarationAttributes prefix, bool direct_linkage) {
  auto loc = peek().loc;
  poll(ctx.opt.cancel, "parse");
  size_t declaration_start = pos;
  auto prefix_annotations = std::exchange(annotations, {});
  Spec spec;
  spec.attrs = std::move(prefix);
  // The attribute may precede the typedef keyword. Start the captured
  // member type after the keyword, just as for a plain typedef.
  while (special_member_declspec() &&
         (ctx.opt.ms_extensions || is("deprecated", 2)))
    windows_declspec(spec);
  bool typedef_decl = take("typedef");
  auto type_start = typedef_decl ? pos : declaration_start;
  attributes(&spec.attrs);
  // [class.access.general] Retain the binding from ordinary lookup, then
  // check it separately for each entity in the declaration.
  vector<TypeAccess> accesses;
  auto base = [&] {
    struct Restore {
      vector<TypeAccess> *&slot;
      vector<TypeAccess> *previous;
      ~Restore() { slot = previous; }
    } restore{specifier_access, specifier_access};
    specifier_access = global && !owner && !fn && !friend_class && !typedef_decl
                           ? &accesses
                           : nullptr;
    // [stmt.pre] A condition can refer to an elaborated type, but its
    // specifier sequence cannot introduce a class or enum definition.
    auto role = decision ? SpecifierUse::Operand
                : global ? SpecifierUse::Declaration
                         : SpecifierUse::BlockDeclaration;
    return specifiers(spec, role, true);
  }();
  // [dcl.link] Only the single-declaration form supplies an implicit
  // extern. The declarations in braces keep their own storage classes.
  if (direct_linkage) {
    if (spec.is_static || spec.external || spec.thread_storage ||
        spec.mutable_field)
      diagnostic(loc, "storage class in a direct linkage specification",
                 "E.linkage.storage");
    spec.external = true;
  }
  // A typedef creates no import slot or exported definition. The SDK
  // uses import macros on both functions and callback type declarations.
  if (typedef_decl && ctx.opt.ms_extensions)
    spec.dll = DllStorage::None;
  if (spec.dll != DllStorage::None &&
      (typedef_decl || decision || is(";") || spec.friend_decl ||
       spec.thread_storage || spec.immediate))
    diagnostic(loc, "invalid DLL declaration", "E.windows.dll");
  auto check_access = [&](Record *context, Function *function = nullptr) {
    if (accesses.empty())
      return;
    Parser probe(ctx, {});
    probe.owner = context;
    probe.fn = function;
    for (auto &use : accesses)
      probe.require_access(use.declaring, use.access, use.name, use.loc,
                           nullptr, use.lookup);
  };
  if (spec.friend_decl) {
    if (!global || !friend_class)
      diagnostic(loc, "friend declaration outside a class", "E.friend.type");
    if (spec.is_static || spec.external || spec.is_virtual || typedef_decl ||
        is(";"))
      diagnostic(loc, "invalid friend declaration", "E.friend.type");
  }
  if (spec.thread_storage) {
    if (typedef_decl || spec.friend_decl || spec.mutable_field ||
        (field && (!spec.is_static || spec.external)) || is(";"))
      diagnostic(loc,
                 "thread_local requires a variable or a static data member",
                 "E.decl.thread");
    // [dcl.stc] A block declaration with thread_local alone implies static.
    if (!global && !spec.external)
      spec.is_static = true;
  }
  if (spec.mutable_field &&
      (!field || typedef_decl || spec.is_static || spec.external ||
       spec.constant || spec.friend_decl))
    diagnostic(loc, "mutable requires a non-static data member",
               "E.decl.mutable");
  if (decision && (spec.is_static || spec.external || spec.init ||
                   spec.inline_decl || typedef_decl))
    diagnostic(loc, "invalid specifier on a condition variable",
               "E.condition.specifier");
  bool anonymous = is(";") && base->object() &&
                   (base->record->anonymous_union ||
                    (field && base->record->anonymous_struct));
  if (anonymous &&
      (typedef_decl || spec.external || spec.mutable_field ||
       (field && spec.is_static) ||
       (global && !field && !ns.contains("__anonymous") && !spec.is_static)))
    diagnostic(loc, "invalid storage class for an anonymous aggregate",
               "E.union.storage");
  if (!anonymous && take(";")) {
    if (spec.aligned)
      diagnostic(loc, "class alignment must follow the class key",
                 "E.align.target");
    // An out-of-class definition can name its private enclosing
    // classes. At this point the complete class-head is available.
    check_access(base && base->object() ? base->record : nullptr);
    spec.attrs.check();
    if (!prefix_annotations.empty())
      diagnostic(loc, "annotation must follow the class or enum key",
                 "E.annotation");
    if (field && owner->anonymous_union)
      diagnostic(loc, "an anonymous union declaration must define a member",
                 "E.union.anonymous");
    if (!base->object() && base->k != K::Enum)
      diagnostic(loc, "declaration does not declare a name");
    return empty(loc);
  }
  if (base->k == K::Auto) {
    size_t save = pos;
    auto pattern = pointer_ops(base);
    if (is("[")) {
      if (field || typedef_decl || spec.external ||
          base->plain == ty.decltype_auto || spec.dll != DllStorage::None)
        error("invalid structured binding declaration");
      spec.attrs.check(global || spec.is_static ? DeclTarget::Other
                                                : DeclTarget::Automatic);
      check_access(nullptr);
      auto names = binding_names();
      bool brace = is("{"), paren = is("(");
      if (!(brace || paren))
        need("=");
      if (paren || brace)
        pop();
      // [basic.scope.pdecl] The names already hide enclosing declarations
      // in the initializer. A range-for declaration has a later locus.
      push();
      for (auto &id : names) {
        auto name = id.text.starts_with("...") ? id.text.substr(3) : id.text;
        auto pending = ctx.variable(name, ty[K::Auto], id.loc, Storage::Local);
        pending->binding = ctx.make(N::Unresolved, id.loc, pending->type);
        scopes.back().vars[name] = pending;
      }
      auto init = expression(2);
      leave();
      if (paren || brace)
        need(paren ? ")" : "}");
      if (decision) {
        since(26, loc, "structured binding in a condition");
        if (!init->type || !init->type->object() ||
            init->type->record->is_union)
          diagnostic(
              loc, "a structured binding condition requires a non-union class",
              "E.condition.variable");
      } else
        need(";");
      return decompose(names, pattern, spec, init, global, nullptr,
                       brace   ? BindingInit::List
                       : paren ? BindingInit::Direct
                               : BindingInit::Copy);
    }
    pos = save;
  }
  Args declarations;
  auto finish = [&]() -> Expr {
    if (declarations.empty())
      return empty(loc);
    if (declarations.size() == 1)
      return declarations.front();
    return ctx.make(N::Block, loc, nullptr, std::move(declarations),
                    "declarations");
  };
  Ty replacement = nullptr;
  auto first_declarator = pos;
  bool data_specialization =
      written_specialization && written_specialization->variable;
  do {
    auto declarator_start = pos;
    auto use = typedef_decl               ? DeclaratorUse::Typedef
               : field && !spec.is_static ? DeclaratorUse::Field
                                          : DeclaratorUse::Ordinary;
    auto d =
        anonymous
            ? Declarator{base,
                         (base->record->is_union ? ".union." : ".struct.") +
                             to_string(ctx.unique++),
                         loc}
        : field && is(":") ? Declarator{base, {}, peek().loc}
                           : declarator(base, false, false, use);
    d.after_comma = declarator_start != first_declarator;
    if (data_specialization &&
        (d.after_comma || spec.is_static || spec.external))
      diagnostic(d.loc, "invalid static data member specialization",
                 "E.template.specialization");
    // F f; declares a function when F denotes a function type. Reuse the
    // normal declaration path so overloads, block scope, members, default
    // arguments and module publication all see the same signature.
    if (!typedef_decl && !d.function && d.type->k == K::Fn) {
      d.named_signature = d.type;
      d.function = true;
      d.variadic = d.type->variadic;
      d.vector_call = d.type->vector_call;
      for (auto type : d.type->params)
        d.params.push_back(ctx.variable("", type, d.loc, Storage::Parameter));
      d.type = d.type->elem;
    }
    if (d.abbreviated())
      d.target_namespace.reset();
    if (d.target_namespace)
      match_namespace_declarator(d);
    DeclaratorScope suffix(ns, d);
    auto target = DeclTarget::Other;
    if (!typedef_decl) {
      if (d.function)
        target = DeclTarget::Function;
      else if (field && !spec.is_static && !is(":"))
        target = DeclTarget::Field;
      else if (!field && !global && !spec.is_static && !spec.external &&
               !spec.thread_storage)
        target = DeclTarget::Automatic;
      else if (global && !field)
        target = DeclTarget::Global;
    }
    spec.attrs.check(target);
    d.attrs.check(target);
    if (spec.aligned && (d.function || typedef_decl))
      diagnostic(loc, "alignas cannot apply to a function or typedef",
                 "E.align.target");
    auto values = prefix_annotations;
    values.insert(values.end(), annotations.begin(), annotations.end());
    annotations.clear();
    if (field && owner->anonymous_struct &&
        (spec.is_static || d.function || member_access != Access::Public ||
         typedef_decl || d.type->ref()))
      diagnostic(d.loc,
                 "expected a public non-static field in an anonymous struct",
                 "E.windows.anonymous");
    if (field && owner->anonymous_union &&
        (spec.is_static || d.function || member_access != Access::Public ||
         typedef_decl))
      diagnostic(d.loc,
                 "an anonymous union requires public non-static data members",
                 "E.union.anonymous");
    if (spec.mutable_field)
      check_mutable(d.type, d.loc, d.function);
    // Preserve the common specifiers but only this declarator, without
    // its name. The initializer belongs to this declarator alone.
    const auto declarator_end = pos;
    auto remember_member = [&](Variable *variable, size_t initializer) {
      if (!field || !template_depth)
        return;
      auto end = tokens.begin() + declarator_end;
      auto id = std::find_if(
          tokens.begin() + declarator_start, end, [&](const Token &t) {
            return t.is(d.name) && t.loc.file == d.loc.file &&
                   t.loc.line == d.loc.line && t.loc.column == d.loc.column;
          });
      if (id == end)
        return;
      auto specifiers = member_pattern(type_start, first_declarator);
      auto index = size_t(id - tokens.begin());
      auto prefix = member_pattern(declarator_start, index);
      auto suffix = member_pattern(index + 1, declarator_end);
      Tokens type(specifiers.begin(), specifiers.end());
      type.insert(type.end(), prefix.begin(), prefix.end());
      type.insert(type.end(), suffix.begin(), suffix.end());
      auto value = member_pattern(initializer, pos);
      ctx.declarations.member_patterns[owner].push_back(
          {d.name, std::move(type), variable,
           Tokens(value.begin(), value.end())});
    };
    if (typedef_decl) {
      declare_alias(d.name, d.type, d.loc, values);
      if (block_scope() && definition_epoch() &&
          (!fixed_type_tokens(type_start, first_declarator) ||
           !fixed_type_tokens(declarator_start, pos)))
        scopes.back().dependent_aliases.push_back(d.name);
      remember_member(nullptr, pos);
      continue;
    }
    if (d.function) {
      annotations = std::move(values);
      if (spec.thread_storage)
        diagnostic(d.loc, "a function cannot have thread storage duration",
                   "E.decl.thread");
      if (!global) {
        if (d.abbreviated())
          diagnostic(d.loc, "a template cannot be declared at block scope",
                     "E.template.scope");
        if (decision || spec.is_static || spec.inline_decl || spec.constant ||
            spec.immediate || d.name.contains("::") ||
            scopes.back().vars.contains(d.name) ||
            scopes.back().has_alias(d.name))
          diagnostic(d.loc, "invalid block-scope function declaration",
                     "E.decl.block");
        auto f = function(d, spec, false, false, true);
        auto &block = scopes.back().block_functions[d.name];
        auto [it, first] = block.parameters.try_emplace(f, d.params);
        auto &params = it->second;
        if (first)
          block.functions.push_back(f);
        else
          for (size_t i = 0; i < params.size(); ++i) {
            if (!d.params[i]->has_initializer())
              continue;
            if (params[i]->has_initializer())
              diagnostic(d.params[i]->loc, "duplicate default argument",
                         "E.param.default");
            params[i] = d.params[i];
          }
        check_default_order(params, d.params);
        if (is(","))
          continue;
        return finish();
      }
      if (!abbreviated_declaration(d, spec, declaration_start)) {
        auto previous = owner;
        if (!owner && !d.target_namespace && d.name.contains("::"))
          if (auto scope = lookup_type(scope_of(d.name), false, nullptr,
                                       LookupKind::TypeOnly);
              scope && scope->object())
            owner = scope->record;
        auto f = function(d, spec);
        check_access(owner, f);
        if (definitions && f && f->defined && !previous && !fn) {
          auto source = std::span(tokens).subspan(declaration_start,
                                                  pos - declaration_start);
          definitions->add(ctx, *f, d.loc, source, !module_prefix().empty());
        }
        if (ctx.opt.overloads && f && f->loc.site &&
            f->loc.site == d.loc.site) {
          f->source_begin = tokens[declaration_start].loc.site;
          f->source_end = tokens[pos - 1].loc.site;
          if (f->defined && f->source_begin && f->source_end) {
            auto links = ctx.observed_declarations.extract(f);
            if (links)
              for (auto id : links.mapped())
                ctx.opt.overloads->definition(id, f->source_begin,
                                              f->source_end);
          }
        }
        owner = previous;
      } else
        check_access(owner);
      if (is(","))
        continue;
      return finish();
    }
    if (spec.friend_decl)
      diagnostic(d.loc, "only a type or function can be a friend",
                 "E.friend.type");
    if (d.type->k == K::Void)
      diagnostic(d.loc, "object cannot have type void");
    if (spec.is_virtual)
      diagnostic(d.loc, "virtual requires a function", "E.virtual.member");
    if (spec.immediate)
      diagnostic(d.loc, "consteval requires a function");
    bool member = field && !spec.is_static;
    if (field && spec.is_static && owner->field(d.name))
      diagnostic(d.loc, "duplicate member '" + d.name + "'", "E.sema");
    bool block_extern = !global && spec.external;
    if (!global && spec.inline_decl)
      diagnostic(d.loc, "a block variable cannot be inline", "E.decl.block");
    if (block_extern && d.name.contains("::"))
      diagnostic(d.loc,
                 "a block extern declaration requires an unqualified name",
                 "E.decl.block");
    auto storage = member                                     ? Storage::Field
                   : global || spec.is_static || block_extern ? Storage::Global
                                                              : Storage::Local;
    if (spec.dll != DllStorage::None &&
        (storage != Storage::Global || (!global && !block_extern) ||
         (!field && spec.dll == DllStorage::Import && spec.constant)))
      diagnostic(d.loc, "invalid DLL variable", "E.windows.dll");
    string name = global && !member ? qualify(d.name) : d.name;
    // A substituted variable template name can contain qualified type
    // arguments. Only a scope operator outside those arguments qualifies
    // the declarator itself.
    bool qualified = global && !scope_of(d.name).empty();
    if (data_specialization)
      specialize_static(name, d.loc);
    if (global && !field && spec.is_static &&
        !(owner && specialization == name)) {
      auto it = ctx.globals.find(name);
      if (it != ctx.globals.end() && !it->second->is_static)
        diagnostic(d.loc,
                   "static follows an external declaration of '" + name + "'",
                   "E.linkage.storage");
    }
    if (!accesses.empty()) {
      auto data = ctx.globals.find(name);
      check_access(qualified && data != ctx.globals.end() ? data->second->owner
                                                          : nullptr);
    }
    const TemplateInstance *variable_instance = nullptr;
    if (global && specialization == name)
      if (auto it = ctx.variable_instances.find(name);
          it != ctx.variable_instances.end())
        variable_instance = &it->second.instance;
    bool member_template = global && owner && specialization == name;
    bool unit_local =
        global && (ns.contains("__anonymous") || local_specialization ||
                   (owner && owner->type->unit_local));
    if (block_extern && !ns.empty())
      name = ns + "::" + name;
    // [class.static.data] An in-class integral constant keeps its
    // initializer when a definition supplies storage. The deprecated
    // constexpr redeclaration similarly introduces no new object.
    if (qualified && !field && !data_specialization && !spec.is_static &&
        is(";")) {
      if (auto it = ctx.globals.find(name); it != ctx.globals.end()) {
        auto prev = it->second;
        if (prev->owner && ((prev->constant && spec.constant) ||
                            (prev->is_static && !prev->inline_storage &&
                             prev->init && prev->type->is_const))) {
          auto type = spec.constant && !d.type->ref() ? ty.qualify(d.type, true)
                                                      : d.type;
          if (spec.thread_storage != prev->thread_storage)
            diagnostic(d.loc,
                       "inconsistent thread_local declaration of '" + name +
                           "'",
                       "E.decl.thread");
          if (type != prev->type)
            diagnostic(d.loc, "conflicting declaration of '" + name + "'",
                       "E.decl.redefinition");
          prev->declared_alignment.merge(spec.aligned ? spec.align : -1,
                                         type->align(), prev->constant,
                                         !prev->constant, d.loc);
          if (!prev->constant) {
            ctx.dll_linkage(prev->symbol,
                            member_dll(prev->owner, spec.dll, d.loc), d.loc,
                            true, unit_local, prev->thread_storage);
            prev->is_static = unit_local || prev->owner->type->unit_local;
            if (spec.attrs.select_any && !prev->is_static)
              ctx.select_any.insert(prev->symbol);
            prev->inline_storage =
                (external_member || spec.attrs.select_any) && !prev->is_static;
            if (prev->image) {
              prev->image->align = std::max(prev->image->align, spec.align);
              prev->image->local = prev->is_static;
              prev->image->weak = prev->inline_storage;
            }
          }
          continue;
        }
      }
    }
    auto v = ctx.variable(name, d.type, d.loc, storage);
    bool fixed_local = !global && !field && !owner && definition_epoch() &&
                       fixed_type_tokens(type_start, first_declarator,
                                         d.type->placeholder()) &&
                       fixed_type_tokens(declarator_start, pos);
    v->nondependent_type =
        fixed_local && !d.type->placeholder() && d.type->k != K::Deduced;
    v->specialized_static = data_specialization;
    v->indeterminate = spec.attrs.indeterminate || d.attrs.indeterminate;
    v->no_unique_address =
        spec.attrs.no_unique_address || d.attrs.no_unique_address;
    if (owner && (field || member_template)) {
      v->owner = owner;
      v->access = member_access;
      if (field)
        v->declared_at = ++owner->declaration_count;
    } else if (qualified) {
      if (auto previous = ctx.globals.find(name);
          previous != ctx.globals.end()) {
        v->owner = previous->second->owner;
        v->access = previous->second->access;
      }
      if (v->owner && spec.is_static)
        diagnostic(d.loc, "static cannot be repeated on a member definition",
                   "E.member.definition");
      if (!v->owner && ctx.names.contains(scope_of(name)))
        diagnostic(d.loc,
                   "no static data member named '" + unqualified(name) +
                       "' in '" + scope_of(name) + "'",
                   "E.member.definition");
    }
    v->constant = spec.constant;
    if (spec.constant && !v->type->placeholder() && !v->type->ref())
      v->type = ty.qualify(v->type, true);
    v->anonymous_union = anonymous && base->record->is_union;
    v->anonymous_struct = anonymous && !base->record->is_union;
    v->thread_storage = spec.thread_storage;
    v->alignment = spec.align;
    if (spec.aligned)
      v->declared_alignment.requested = spec.align;
    v->block_static = spec.is_static && !global;
    v->mutable_field = spec.mutable_field;
    // [basic.link] Only a non-volatile, const-qualified namespace
    // variable gets implicit internal linkage. A constexpr definition
    // can supply storage for a static member first declared as const.
    v->is_static =
        spec.is_static ||
        (global && !field && !v->owner && !v->type->ref() &&
         (spec.constant || v->type->is_const) && !v->type->is_volatile &&
         !spec.external && !spec.inline_decl && spec.dll != DllStorage::Import);
    if (module_scope && !field && global && !module_scope->private_fragment &&
        !ns.contains("__anonymous")) {
      // A qualified definition of a static member stays in class
      // scope, including within an exported namespace definition.
      if (exporting && !v->owner && ctx.globals.contains(name) &&
          !ctx.modules->exported_names.contains(name))
        diagnostic(d.loc, "export follows non-exported variable declaration",
                   "E.module.redeclaration");
      if (spec.is_static && exporting)
        diagnostic(d.loc, "cannot export a variable with internal linkage",
                   "E.module.linkage");
      if (module_scope->interface && !spec.is_static && !unit_local)
        check_exposure(d.loc, d.type);
      v->is_static = spec.is_static;
    }
    if (storage == Storage::Global) {
      unit_local |= v->owner && v->owner->type->unit_local;
      v->inline_storage = (global &&
                           (spec.inline_decl ||
                            ((field || member_template) && spec.constant)) &&
                           (!spec.is_static || field || member_template)) ||
                          (v->block_static && fn && fn->weak);
      if (global && !field && v->owner && external_member)
        v->inline_storage = true;
      // Implicit and explicit instantiations have one shared definition
      // across translation units. An explicit specialization follows
      // ordinary object rules, including its own inline specifier.
      if (variable_instance) {
        v->is_static = false;
        v->inline_storage |= !variable_instance->explicit_specialization;
      }
      if (unit_local) {
        v->inline_storage = false;
        v->is_static = true;
      } else if (v->inline_storage)
        v->is_static = false;
      v->c_link = c_link && !v->owner && !v->is_static;
      if (global && !v->owner && module_scope && linkage_spec &&
          (!ctx.globals.contains(name) || ctx.globals.at(name)->name != name))
        ctx.modules->global_names.insert(v->name);
      v->symbol = global || block_extern
                      ? v->object_symbol(ctx)
                      : ".Lcf.local." + to_string(ctx.unique++);
      if (v->block_static && v->inline_storage)
        v->symbol = "__cf_static_" + hex_bytes(fn->symbol) + "_" +
                    to_string(local_static_index++);
      if (module_scope && v->is_static && !v->owner && !v->block_static)
        v->symbol += module_scope->local_suffix;
    }
    if (field && take(":")) {
      if (!member || spec.constant || spec.aligned)
        diagnostic(
            d.loc,
            "bit-field cannot be static, constexpr or explicitly aligned",
            "E.bitfield.specifier");
      set_bit_field_width(*v, expression(3));
      if (name.empty() &&
          (d.type->is_const || d.type->is_volatile || is("=") || is("{")))
        diagnostic(
            d.loc,
            "unnamed bit-field cannot have cv qualifiers or an initializer",
            "E.bitfield.unnamed");
    }
    bool equal = take("=");
    const auto initializer_start = pos;
    bool direct = !equal && (is("{") || is("("));
    if (block_extern && (equal || direct))
      diagnostic(d.loc,
                 "a block-scope extern declaration cannot have an initializer",
                 "E.decl.block");
    if (decision && (d.type->array() || (!equal && !is("{"))))
      diagnostic(d.loc,
                 "condition variable requires a brace-or-equal-initializer and "
                 "non-array type",
                 "E.condition.initializer");
    bool member_declaration = (field || member_template) && spec.is_static &&
                              !spec.inline_decl && !spec.constant;
    bool in_class_constant = member_declaration && (equal || direct);
    if (in_class_constant && (!v->type->is_const || v->type->is_volatile ||
                              !(v->type->integral() || v->type->k == K::Enum)))
      diagnostic(d.loc,
                 "initializer requires an inline member or a non-volatile "
                 "const integral or enumeration type",
                 "E.member.initializer");
    // An in-class, non-inline static member declaration may name the
    // still incomplete enclosing type. Its definition follows the class.
    // [temp.expl.spec] Only a specialization with an initializer
    // defines the member. A bare declaration never emits storage.
    v->external =
        (data_specialization || spec.external ||
         (!field && spec.dll == DllStorage::Import) || member_declaration) &&
        !equal && !direct;
    // [temp.inst] The declaration of an inline static member is needed
    // before its initializer. A placeholder still needs its initializer
    // now to determine the type of the member.
    bool delay_data = field && spec.is_static &&
                      (spec.inline_decl || spec.constant) && !external_member &&
                      !specialization.empty() && !v->type->placeholder() &&
                      v->type->k != K::Deduced &&
                      (!v->type->ref() || !v->type->elem->placeholder());
    // An explicit instantiation declaration need not instantiate the
    // initializer. Retain it for deduction and constant evaluation.
    bool extern_instance =
        variable_instance &&
        variable_instance->instantiation == Instantiation::Declaration &&
        !spec.constant && !d.type->placeholder() && d.type->k != K::Deduced &&
        !(d.type->ptr() && d.type->elem->placeholder()) && !d.type->ref() &&
        !(d.type->is_const && (d.type->integral() || d.type->k == K::Enum));
    v->external |= delay_data || extern_instance;
    if (!v->external)
      complete_class(d.type, d.loc);
    if (!member) {
      if (!global && (spec.is_static || block_extern)) {
        check_redeclaration(d.name, d.loc);
        auto &bindings = scopes.back().vars;
        auto prior = bindings.find(d.name);
        if (prior != bindings.end() &&
            (!block_extern || prior->second->storage != Storage::Global ||
             prior->second->block_static))
          diagnostic(d.loc, "redefinition of '" + d.name + "'",
                     "E.decl.redefinition");
        auto binding = v;
        if (block_extern) {
          if (ctx.globals.contains(name))
            binding = ctx.globals.at(name);
          else
            binding = ctx.block_externals.emplace(name, v).first->second;
          if (binding->thread_storage != v->thread_storage)
            diagnostic(d.loc,
                       "inconsistent thread_local declaration of '" + name +
                           "'",
                       "E.decl.thread");
          if (binding->type != v->type &&
              !(v->type->array() && !v->type->count && binding->type->array() &&
                binding->type->elem == v->type->elem))
            diagnostic(d.loc, "conflicting declaration of '" + name + "'",
                       "E.decl.redefinition");
          binding->declared_alignment.merge(
              v->declared_alignment.requested,
              v->type->incomplete() ? 0 : v->type->align(), !binding->external,
              false, v->loc);
          v->symbol = binding->symbol;
        }
        bindings[d.name] = binding;
      } else
        declare(v);
      // Check after declare() has inherited any preceding extern
      // linkage, in particular for a const-qualified definition.
      ctx.check_c_name(*v);
      if (spec.attrs.select_any) {
        if (spec.is_static || (v->is_static && !unit_local))
          diagnostic(spec.attrs.select_any,
                     "selectany requires external linkage",
                     "E.windows.declspec");
        if (!unit_local)
          ctx.select_any.insert(v->symbol);
      }
      if (global && !v->is_static && ctx.select_any.contains(v->symbol))
        v->inline_storage = true;
    }
    auto check_dll = [&] {
      if (storage != Storage::Global || v->block_static)
        return;
      auto dll = member_dll(v->owner, spec.dll, d.loc);
      // An imported class may supply an inline or constant
      // initializer. Only its provider emits storage.
      bool defined = !v->external && !field;
      if (!field && dll == DllStorage::Import) {
        auto it = ctx.globals.find(name);
        defined |= it != ctx.globals.end() && !it->second->external;
        if (v->c_link)
          defined |= !ctx.c_objects.at(unqualified(name))->external;
      }
      ctx.dll_linkage(v->symbol, dll, d.loc, defined,
                      unit_local || (v->is_static && !v->owner),
                      v->thread_storage);
    };
    if (extern_instance) {
      check_dll();
      if (equal || direct)
        capture_initializer(v->loc, false, equal);
      continue;
    }
    if (delay_data) {
      check_dll();
      Tokens source(tokens.begin() + declaration_start,
                    tokens.begin() + first_declarator);
      source.insert(source.end(), tokens.begin() + declarator_start,
                    tokens.begin() + pos - size_t(equal));
      if (equal || direct) {
        auto init = capture_initializer(v->loc, false, equal);
        source.insert(source.end(), init.begin(), init.end());
      }
      remember_member(v, initializer_start);
      source.push_back({Kind::Punct, ";", v->loc});
      ctx.static_definitions.emplace(
          v, StaticDefinition{
                 {std::move(source), scopes, ns, owner, template_depth}, true});
      continue;
    }
    if (anonymous) {
      auto inject = [&](auto &&self, Variable *part) -> void {
        if (part->injects_members()) {
          for (auto child : part->type->record->fields)
            self(self, child);
          return;
        }
        if (member) {
          if (owner->field(part->name) ||
              ctx.globals.contains(owner->name + "::" + part->name) ||
              ctx.overloads.contains(owner->name + "::" + part->name))
            diagnostic(part->loc,
                       "conflicting anonymous aggregate member '" + part->name +
                           "'",
                       "E.union.conflict");
          return;
        }
        // The binding is a projection of one object. It must not
        // allocate another slot or generate its own global symbol.
        auto alias =
            ctx.variable(global ? qualify(part->name) : part->name, part->type,
                         part->loc, global ? Storage::Global : Storage::Local);
        alias->binding =
            this->member(ctx.use(v, part->loc), part->name, part->loc, false);
        declare(alias, true);
        if (global)
          publish(alias->name, nullptr, alias);
      };
      for (auto part : d.type->record->fields)
        inject(inject, part);
    }
    if (global && !field && !anonymous && !v->owner)
      publish(name, nullptr, v);
    // [basic.scope.class] The initializer after a qualified declarator-id
    // is in the scope of its class, with access to private members.
    auto previous_owner = owner;
    if (global && !field && v->owner)
      owner = v->owner;
    auto previous_initializer = namespace_initializer;
    if (global && !field && !v->owner)
      namespace_initializer = v;
    Expr init = nullptr;
    Ty type = d.type;
    if (v->block_static)
      ++static_init_depth;
    if (member && (equal || is("{")))
      save_default(v, equal);
    else if (direct && is("(")) {
      auto where = pop().loc;
      auto args = list(")");
      if (type->placeholder()) {
        if (args.size() != 1)
          diagnostic(where, "auto requires exactly one initializer");
        init = args.front();
      } else
        init = ctx.make(N::Init, where, nullptr, std::move(args), "direct");
    } else if (is("{"))
      init = braced();
    else if (equal)
      init = expression(2);
    if (field && spec.is_static)
      remember_member(v, initializer_start);
    namespace_initializer = previous_initializer;
    if (v->block_static)
      --static_init_depth;
    if (fixed_local && d.type->placeholder() && fixed_argument(init))
      v->nondependent_type = true;
    type = type->k == K::Deduced
               ? deduce_class(type, init, d.loc, equal)
               : deduce_variable(type, init, !equal, replacement, d.loc);
    constrain_deduction(spec.type_constraint, d.type, type, d.loc);
    if (spec.constant && !type->ref())
      type = ty.qualify(type, true);
    type = array_bound(type, init, d.loc);
    // A Microsoft data name encodes the deduced type. Do not leave
    // a placeholder in the symbol or the DLL import/export tables.
    bool redecorate = global && !member && !v->is_static &&
                      ctx.opt.target.abi == Target::MSVC && type != v->type;
    v->type = type;
    if (redecorate)
      v->symbol = v->object_symbol(ctx);
    check_dll();
    if (!v->external && type != d.type)
      complete_class(type, d.loc);
    if (!v->external && type->object() && type->record->abstract)
      diagnostic(d.loc, "object of abstract class type '" + type->name + "'",
                 "E.class.abstract");
    if (!v->external && type->incomplete() &&
        !(member && !v->pending_default && flexible_member(type)))
      diagnostic(d.loc, "incomplete object type '" + type->name + "'");
    if (!member && !v->external)
      require_destructor(type, d.loc);
    // A packing directive can intervene even between two declarators
    // of one member declaration. Use the state at the delimiter.
    if (member)
      v->packing = owner->packed_members || spec.attrs.packed || d.attrs.packed
                       ? 1
                       : peek().packing;
    if (spec.align && spec.align < (member ? field_alignment(type, v->packing)
                                           : type->align()))
      diagnostic(d.loc, "alignas weakens natural alignment");
    if (init) {
      bool list_init = init->kind == N::Init && init->text != "direct";
      if (list_init)
        v->init = equal ? convert(init, type) : direct_list(type, init);
      else
        v->init = initialize(type, init);
    } else if (!member && !v->external) {
      if (type->ref())
        diagnostic(d.loc, "reference must have an initializer");
      if (spec.constant && !type->aggregate())
        diagnostic(d.loc, "constexpr object requires an initializer",
                   "E.init.const");
      v->init = default_initialize(type, d.loc);
      v->vacuous_initialization =
          storage == Storage::Local && default_construction_of(type).trivial;
    }
    if (!values.empty()) {
      if (name.empty() || block_extern || d.name.contains("::"))
        diagnostic(d.loc, "annotation cannot apply to this declaration",
                   "E.annotation");
      attach_annotations(values, v);
    }
    if (member) {
      add_field(*owner, *v);
      continue;
    }
    // [basic.link] Non-local constexpr/inline variable initializers in a
    // module interface cannot expose TU-local variables or functions.
    // A constant call folded to a non-address scalar value does not expose
    // the callee.
    if (v->init && module_scope && module_scope->interface &&
        !module_scope->private_fragment && storage == Storage::Global &&
        !field && !owner && !ns.contains("__anonymous") && !v->is_static &&
        !unit_local && (v->constant || v->inline_storage)) {
      bool pure_const = false;
      if (v->constant && v->type->scalar() && !v->type->ptr() &&
          !v->type->ref() && !v->type->member()) {
        if (auto c = try_constant(ctx, v->init, false); c && c->address.empty())
          pure_const = true;
      }
      if (!pure_const)
        check_body_exposure(d.loc, v->init, v->type->ref(), nullptr);
    }
    if (storage == Storage::Global && ctx.reflections &&
        ctx.reflections->active && !v->constant && consteval_only(type))
      diagnostic(
          d.loc,
          "static or thread storage of consteval-only type requires constexpr",
          "E.reflect.storage");
    // [expr.const] A successful static initialization alone does not
    // permit value substitution. In particular constinit can designate
    // a writable object. Its initializer is still checked below.
    bool integral_constant = type->is_const && !type->is_volatile &&
                             (type->integral() || type->k == K::Enum);
    if (v->init && type->scalar() && !type->member_function() &&
        (spec.constant || integral_constant)) {
      bool pointer = type->ptr() && spec.constant && storage == Storage::Local;
      auto c =
          try_constant(ctx, v->init, !pointer && (spec.constant || spec.init));
      if (c && c->address.empty())
        v->folded = ctx.literal(d.loc, type->plain, c->bits);
      else if (pointer)
        static_initialize(ctx, *v, true);
    }
    if (spec.init && storage != Storage::Global)
      diagnostic(d.loc, "constinit requires static or thread storage duration",
                 "E.init.constinit");
    if (storage == Storage::Global && v->init &&
        (type->ref() || type->aggregate())) {
      bool required = spec.constant || spec.init;
      unsigned index = 0;
      auto save = [&](Expr init, Ty list) -> Expr {
        string kind = list ? "list" : "temporary";
        auto name = v->inline_storage
                        ? "__cf_" + kind + "_" + hex_bytes(v->symbol)
                        : ".Lcf." + kind + "." + to_string(ctx.unique++);
        if (v->inline_storage && ++index > 1)
          name += "_" + to_string(index);
        auto tmp = ctx.variable(name, init->type, init->loc, Storage::Global);
        tmp->symbol = name;
        tmp->is_static = !v->inline_storage;
        tmp->inline_storage = v->inline_storage;
        tmp->block_static = v->block_static;
        tmp->thread_storage = v->thread_storage;
        tmp->constant = spec.constant;
        tmp->init = init;
        static_initialize(ctx, *tmp, required);
        if (tmp->image)
          check_immediate_result(ctx, *tmp);
        else
          resolve_immediate(ctx, tmp->init);
        if (tmp->block_static) {
          auto node = ctx.make(N::Decl, init->loc, nullptr, {tmp->init});
          node->var = tmp;
          declarations.push_back(node);
        }
        auto object = ctx.use(tmp, init->loc);
        if (!list)
          return object;
        auto data = decay(object);
        auto size = ctx.literal(init->loc, ty.size_type(), init->type->count);
        auto tail = list->record->fields.back()->type->ptr()
                        ? binary("+", data, size, init->loc)
                        : size;
        return ctx.make(N::Init, init->loc, list, {data, tail});
      };
      v->init = prepare_static(ctx, v->init, type->ref(), required, save);
    }
    if (storage == Storage::Global ||
        (spec.constant &&
         (type->aggregate() || type->member_function() || type->ref())))
      static_initialize(ctx, *v,
                        spec.constant || spec.init || in_class_constant);
    // [dcl.constexpr] Constant initialization alone does not make an
    // object a valid constexpr variable. A constinit object, in contrast,
    // can have a non-constexpr destructor.
    if (spec.constant && !v->external && !type->ref() &&
        !literal_type(type, ctx.opt.dialect.year))
      diagnostic(d.loc, "constexpr object must have literal type",
                 "E.constexpr");
    if (v->image)
      check_immediate_result(ctx, *v);
    else if (storage == Storage::Global)
      resolve_immediate(ctx, v->init);
    owner = previous_owner;
    if (definitions && global && !field && !fn && !owner && v->inline_storage) {
      auto input = std::span(tokens);
      definitions->add(ctx, *v,
                       input.subspan(declaration_start,
                                     first_declarator - declaration_start),
                       input.subspan(declarator_start, pos - declarator_start),
                       !module_prefix().empty());
    }
    if (storage == Storage::Local || v->block_static) {
      auto node =
          ctx.make(N::Decl, d.loc, nullptr, v->init ? Args{v->init} : Args{});
      node->var = v;
      declarations.push_back(node);
    }
  } while (!decision && take(","));
  if (!decision)
    need(";");
  return finish();
}
Function *Parser::function(const Declarator &d, const Spec &spec, bool ctor,
                           bool dtor, bool block) {
  auto written = std::exchange(written_specialization, nullptr);
  Function current;
  current.block_only = block;
  current.name =
      block ? (ns.empty() ? "" : ns + "::") + d.name : qualify(d.name);
  current.params = d.params;
  // A block declaration can be the first declaration of this function.
  // Keep the defaults on the block's parameters, even in that case.
  if (block)
    for (auto &v : current.params)
      if (v->has_initializer()) {
        auto value = ctx.variable(v->name, v->type, v->loc, Storage::Parameter);
        value->indeterminate = v->indeterminate;
        v = value;
      }
  spec.attrs.check(DeclTarget::Function);
  const auto &no_return =
      d.attrs.no_return ? d.attrs.no_return : spec.attrs.no_return;
  current.no_return = bool(no_return);
  current.no_inline = d.attrs.no_inline || spec.attrs.no_inline;
  current.loc = d.loc;
  current.result = d.type;
  current.return_constraint = spec.type_constraint;
  current.variadic = d.variadic;
  current.vector_call = d.vector_call;
  current.constant = spec.constant || spec.immediate;
  current.template_order = template_order;
  current.immediate = spec.immediate;
  current.owner = block ? nullptr : owner;
  if ((ctor || dtor) && current.owner && current.constant &&
      ctx.opt.dialect.year < 26 && !current.owner->virtual_bases.empty() &&
      specialization.empty())
    diagnostic(d.loc,
               "constexpr constructor or destructor of a class with virtual "
               "bases requires C++26",
               "E.constexpr.virtual-base");
  if (current.owner)
    current.access = member_access;
  if (friend_class && spec.friend_decl)
    current.hidden_in.push_back(friend_class);
  current.local = (!owner && spec.is_static) || ns.contains("__anonymous") ||
                  local_specialization || (owner && owner->type->unit_local) ||
                  (friend_class && friend_class->type->unit_local);
  if (exporting && !owner && current.local)
    diagnostic(d.loc, "cannot export a function with internal linkage",
               "E.module.linkage");
  if (module_scope && module_scope->interface &&
      !module_scope->private_fragment && !owner && !friend_class &&
      !current.local && !spec.is_static && !ns.contains("__anonymous")) {
    check_exposure(d.loc, current.result);
    for (auto v : current.params) {
      auto param = v->type;
      if (param->ref())
        param = param->elem;
      check_exposure(v->loc, param);
    }
  }
  current.set_linkage(current.local);
  // Class-specific allocation and deallocation functions are static
  // even if their declarations omit the static specifier.
  auto id = unqualified(d.name);
  bool storage_operator = is_storage_operator(id);
  if (storage_operator && !owner && (!ns.empty() || spec.is_static))
    diagnostic(d.loc,
               "a global allocation or deallocation function must have "
               "external linkage in the global namespace",
               "E.allocation.scope");
  current.is_static = owner && (spec.is_static || storage_operator);
  if (current.explicit_object()) {
    // A qualified friend can redeclare an existing member function.
    // A non-member friend has no owner and cannot declare an object.
    if (!owner || block || ctor || dtor)
      diagnostic(d.loc, "explicit object parameter requires a member function",
                 "E.object.context");
    if (current.is_static || spec.is_virtual || is("const") || is("volatile") ||
        is("&") || is("&&"))
      diagnostic(d.loc,
                 "an explicit object member cannot be static, virtual, "
                 "cv-qualified or ref-qualified",
                 "E.object.qualifier");
    if (owner->lambda && !owner->captureless) {
      auto t = current.params.front()->type;
      if (t->ref())
        t = t->elem;
      if (!t->object() || t->record->offset_to(owner, false) < 0)
        diagnostic(d.loc,
                   "capturing lambda requires its closure or a derived class "
                   "as object",
                   "E.object.lambda");
    }
  }
  if (owner && (d.name == "operator[]" || d.name == "operator()")) {
    // The MSVC headers use static call operators in C++20. Accept this
    // extension only when opted into the Windows compatibility mode.
    if (current.is_static &&
        !(ctx.opt.ms_extensions && ctx.opt.target.windows_x64()))
      since(23, d.loc, "this static operator");
    if (d.name == "operator[]" &&
        (current.params.size() != 1 || current.variadic))
      since(23, d.loc, "non-unary subscripting");
  }
  current.c_link = c_link && !owner && !current.local;
  current.ctor = ctor;
  current.dtor = dtor;
  current.is_virtual = spec.is_virtual;
  if (dtor && (!d.params.empty() || current.variadic || current.is_static))
    diagnostic(d.loc, "invalid destructor declaration", "E.dtor.signature");
  if (current.is_virtual && (!current.method() || ctor || owner->is_union))
    diagnostic(d.loc,
               "virtual requires a non-static member function other than a "
               "constructor",
               "E.virtual.member");
  current.instantiated = !block && !specialization.empty();
  auto declaring_class = friend_class ? friend_class : current.owner;
  // A non-template member of a nested class is still an ordinary
  // overload, even when its enclosing class is a specialization.
  current.function_template = current.instantiated && instantiating_function;
  if (current.function_template && !current.owner && !friend_class &&
      ctx.global_attachment(*instantiating_function) &&
      ModuleVisibility::relative(current.name) ==
          ModuleVisibility::relative(instantiating_function->name))
    current.name = instantiating_function->name;
  // Constraints on the enclosing class do not distinguish its members.
  current.constrained = current.function_template && constrained;
  current.explicit_ctor = spec.explicit_ctor;
  current.inline_decl = spec.inline_decl || current.constant;
  current.weak =
      !current.local && (current.inline_decl || current.instantiated);
  if (auto type = d.named_signature) {
    if (type->qualified_function() && !current.method())
      diagnostic(d.loc, "qualified function type requires a non-static member",
                 "E.type.function");
    if (is("const") || is("volatile") || is("&") || is("&&") ||
        is("noexcept") || is("->"))
      diagnostic(peek().loc, "cannot add qualifiers to a named function type",
                 "E.type.function");
    current.is_const = type->function_const;
    current.is_volatile = type->function_volatile;
    current.ref_qualifier = type->function_ref;
    current.no_throw = current.explicit_noexcept = type->no_throw;
  }
  while (is("const") || is("volatile")) {
    auto specifier = pop();
    if (!current.method() || ctor || dtor)
      diagnostic(specifier.loc,
                 "cv-qualifier requires an ordinary non-static member function",
                 "E.class.cv");
    auto &cv = specifier.is("const") ? current.is_const : current.is_volatile;
    if (cv)
      diagnostic(specifier.loc, "duplicate function cv-qualifier",
                 "E.class.cv");
    cv = true;
  }
  if (current.method()) {
    if (take("&"))
      current.ref_qualifier = K::Ref;
    else if (take("&&"))
      current.ref_qualifier = K::RRef;
    if ((ctor || dtor) && current.ref_qualifier != K::Void)
      diagnostic(d.loc, "invalid ref-qualifier on special member",
                 "E.class.ref");
  }
  // Parameter scope extends through the exception specification,
  // trailing return type and trailing requires-clause ([basic.scope.param]).
  push();
  for (auto v : current.params)
    declare(v);
  auto enclosing_self = self;
  if (current.implicit_object()) {
    auto t = ty.ptr(
        ty.qualify(current.owner->type, current.is_const, current.is_volatile));
    self = ctx.variable("this", t, d.loc, Storage::Parameter);
  }
  // A constrained-out specialization must not instantiate a dependent
  // exception specification ([temp.inst], [except.spec]).
  std::optional<Tokens> exception_condition;
  if (take("noexcept")) {
    current.explicit_noexcept = true;
    current.no_throw = true;
    if (is("("))
      exception_condition = group("(", ")");
  }
  if (storage_operator && id.starts_with("operator delete") &&
      !current.explicit_noexcept)
    current.no_throw = true;
  DeclarationAttributes trailing_attrs;
  attributes(&trailing_attrs, nullptr, &current);
  current.no_inline |= bool(trailing_attrs.no_inline);
  auto function_annotations = std::exchange(annotations, {});
  if (take("->")) {
    if (current.result != ty[K::Auto])
      diagnostic(d.loc, "trailing return type requires auto");
    Spec trailing;
    // Merely declaring the result type does not require its definition.
    // Complete it at a call or when demanding the actual body.
    current.result =
        declarator(specifiers(trailing, SpecifierUse::Type, true), false, true)
            .type;
    current.return_constraint = std::move(trailing.type_constraint);
  }
  std::optional<MemberConstraint> pending;
  if (is("requires")) {
    if (!current.function_template &&
        (!declaring_class || !declaring_class->name.contains("<")))
      diagnostic(peek().loc, "constraints require a templated declaration",
                 "E.constraint.context");
    // [temp.inst] Class instantiation alone does not require the
    // satisfaction of every member constraint. Retain even unsatisfied
    // copy and move declarations, since they inhibit implicit operations.
    if (current.owner && !current.function_template && !dtor &&
        !current.is_virtual && d.name != "operator==" &&
        d.name != "operator<=>") {
      pending.emplace(
          MemberConstraint{DelayedBody{requires_clause(), scopes, ns,
                                       declaring_class, template_depth},
                           self});
    } else {
      Tokens clause = requires_clause();
      Parser p(ctx, clause);
      p.scopes = scopes;
      p.owner = declaring_class;
      p.self = self;
      p.ns = ns;
      p.template_depth = template_depth;
      if (packed_class && !current.function_template)
        p.expand_packs();
      // The function specialization key includes the overload identity.
      bool satisfied = current.function_template
                           ? p.check_constraint(nullptr, specialization)
                           : p.constraint_expression(p.tokens);
      if (!satisfied) {
        read_contracts(current);
        if (ctor)
          skip_ctor_initializers();
        if (is("{") || is("try"))
          skip_statement();
        else {
          if (take("="))
            pop();
          need(";");
        }
        self = enclosing_self;
        leave();
        return nullptr;
      }
      if (current.owner && !current.function_template) {
        current.constraint_satisfied = true;
        pending.emplace(
            MemberConstraint{DelayedBody{std::move(clause), scopes, ns,
                                         declaring_class, template_depth},
                             self});
      }
    }
    current.constrained = true;
  }
  // [except.spec] A viable overload may never be selected. Delay the
  // exception condition independently of its associated constraints.
  std::optional<ExceptionCondition> delayed_spec;
  if (exception_condition && current.instantiated && !current.is_virtual &&
      !dtor && !storage_operator) {
    // A pending transfer specification must be checked on demand before
    // propagating a non-throwing result to an enclosing defaulted member.
    if (transfer_member(current))
      current.no_throw = false;
    delayed_spec.emplace(
        ExceptionCondition{DelayedBody{std::move(*exception_condition), scopes,
                                       ns, owner, template_depth},
                           self, friend_class});
  } else if (exception_condition) {
    Parser condition(ctx, std::move(*exception_condition));
    condition.scopes = scopes;
    condition.specialization_declarator = specialization_declarator;
    condition.ns = ns;
    condition.owner = owner;
    condition.friend_class = friend_class;
    condition.self = self;
    condition.template_depth = template_depth;
    current.no_throw = condition.constant_condition(condition.expression());
    if (!condition.done())
      condition.error("trailing tokens in exception specification");
  }
  while (owner && (is("override") || is("final"))) {
    auto keyword = pop();
    auto &flag =
        keyword.is("override") ? current.is_override : current.is_final;
    if (flag)
      diagnostic(keyword.loc, "duplicate virtual specifier",
                 "E.virtual.member");
    flag = true;
  }
  current.contracts = read_contracts(current);
  self = enclosing_self;
  leave();
  if (current.name == "main") {
    if (current.vector_call)
      diagnostic(d.loc, "main cannot have a vector calling convention",
                 "E.windows.vectorcall");
    if (current.result != ty[K::Int] || current.constant || current.local ||
        current.weak)
      diagnostic(d.loc, "invalid declaration of main");
  }
  if (spec.attrs.restrict_result && !current.result->ptr() &&
      !current.result->placeholder())
    diagnostic(spec.attrs.restrict_result,
               "restrict requires a function returning a pointer",
               "E.windows.declspec");
  if (current.result->array() || current.result->k == K::Fn)
    diagnostic(d.loc, "invalid function return type");
  bool another =
      d.function && is(",") && !spec.friend_decl && !current.function_template;
  if (block && !is(";") && !another)
    diagnostic(d.loc, "expected a block-scope function declaration",
               "E.decl.block");
  if (storage_operator)
    check_storage_operator(current);
  bool defined = is("{") || is(":") || is("=") || is("try");
  bool pure_specifier = current.method() && is("=") && is("0", 1);
  if (d.after_comma && defined && !pure_specifier)
    diagnostic(d.loc, "a function definition must be a separate declaration",
               "E.decl.definition");
  if (d.named_signature && ((defined && !pure_specifier) || is("(")))
    diagnostic(d.loc, "a function definition requires a function declarator",
               "E.type.function");
  // [dcl.inline], [class.friend] An in-class definition is implicitly
  // inline in the global module. A function defaulted on its first
  // declaration remains inline even in a named module.
  if (defined && declaring_class && !declaring_class->complete &&
      (is("=") ? is("default", 1) || is("delete", 1) : !module_scope)) {
    current.inline_decl = true;
    current.weak = !current.local;
  }
  // [class.friend] A qualified friend can grant access to an existing
  // function, but cannot provide its definition here.
  if (defined && spec.friend_decl && friend_class &&
      (d.name.contains("::") || friend_class->enclosing_function))
    diagnostic(d.loc,
               "a friend definition requires an unqualified name "
               "in a non-local class",
               "E.friend.definition");
  if (current.contracts) {
    if (current.is_virtual || current.is_override || current.is_final ||
        (is("=") && (is("delete", 1) || is("0", 1))))
      diagnostic(d.loc, "virtual or deleted function with contract specifiers",
                 "E.contract.function");
    if (!defined && !current.instantiated && current.result->placeholder())
      for (auto &c : current.contracts->list)
        if (c.result.id())
          diagnostic(c.result.loc,
                     "result binding requires a definition "
                     "when the return type is deduced",
                     "E.contract.result");
  }
  check_immediate_signature(ctx, current, is("=") && is("default", 1));
  if (friend_class && spec.friend_decl &&
      (d.friend_args || (!current.owner && d.name.contains("::")))) {
    auto granted = friend_target(current, d);
    if (granted->function_template) {
      require_access(*granted, d.loc, granted->owner);
      if (spec.inline_decl || spec.constant || spec.immediate ||
          std::ranges::any_of(d.params,
                              [](auto p) { return p->has_initializer(); }))
        diagnostic(d.loc, "invalid declaration of a friend specialization",
                   "E.friend.function");
      if (granted->no_throw != current.no_throw)
        diagnostic(d.loc,
                   "incompatible exception specification for friend '" +
                       d.name + "'",
                   "E.friend.function");
      friend_class->friend_functions.insert(granted);
      need(";");
      return granted;
    }
    // Use the actual declaring namespace, including inline namespaces.
    // The usual redeclaration checks still apply to this function.
    current.name = granted->name;
  }
  bool specialized =
      current.instantiated && (!friend_class || current.function_template);
  current.symbol = ctx.mangle(
      current, specialized ? string_view(specialization) : string_view{},
      instantiating_function,
      current.function_template ? &scopes.back() : nullptr,
      module_scope && linkage_spec);
  if (module_scope && current.local && !current.owner)
    current.symbol += module_scope->local_suffix;
  if (pending)
    current.symbol += "$Q" + hex_bytes(render(pending->clause.tokens, true));
  Function *target = nullptr;
  if (written) {
    if (spec.is_static || spec.external || spec.friend_decl)
      diagnostic(d.loc, "invalid specifier on function specialization",
                 "E.template.specialization");
    auto action = written_instantiation;
    if (action != Instantiation::Implicit &&
        (spec.inline_decl || spec.constant || spec.immediate || !is(";")))
      diagnostic(d.loc, "invalid explicit instantiation of a function",
                 "E.template.instantiation");
    // [except.spec] A destructor specialization with no written
    // exception specification gets the one implied by its subobjects.
    // The primary might instead have an explicit noexcept condition.
    if (dtor && !current.explicit_noexcept)
      current.no_throw =
          std::ranges::all_of(current.owner->fields, [&](auto field) {
            if (field->is_virtual_base && current.owner->abstract &&
                !current.owner->virtual_destructor)
              return true;
            return destruction_of(field->type).no_throw;
          });
    target = specialization_target(current, *written);
    specialization_declarator = false;
    if (action != Instantiation::Implicit) {
      need(";");
      instantiate_definition(*target, action, d.loc);
      return target;
    }
    current.name = target->name;
    current.symbol = target->symbol;
    current.pattern = target->pattern;
    current.explicit_specialization = true;
    current.function_template = target->function_template;
    if (current.owner) {
      current.declared_at = target->declared_at;
      current.access = target->access;
      current.is_static = target->is_static;
      current.is_virtual = target->is_virtual;
      current.is_override = target->is_override;
      current.is_final = target->is_final;
      current.explicit_ctor = target->explicit_ctor;
      current.vslot = target->vslot;
      current.weak = current.inline_decl = spec.inline_decl || current.constant;
    }
    current.template_order = target->template_order;
    current.constrained = target->constrained;
    current.local = target->local;
    current.local_closure_symbol = target->local_closure_symbol;
    current.weak &= !current.local;
  }
  if (module_scope && !block && !current.owner && !current.instantiated &&
      !current.explicit_specialization) {
    auto path = prior_header_name(current.name);
    if (!path.empty()) {
      auto it = ctx.overloads.find(path);
      if (it != ctx.overloads.end())
        for (auto prior : it->second)
          if (!prior->owner && !prior->instantiated &&
              !semantic_context().hidden_header_name(
                  path, prior->first_declaration) &&
              d.matches_parameters(*prior))
            same_module_entity(current.name, prior->name, true, d.loc);
    }
  }
  auto &set = ctx.overloads[current.name];
  // Distinct function templates can substitute to the same parameter
  // and return types with the same template arguments. A Microsoft
  // decorated name then cannot distinguish the overload candidates.
  auto instance = target;
  if (!instance && current.function_template)
    if (auto it = ctx.instantiated.find(specialization);
        it != ctx.instantiated.end())
      instance = it->second;
  Function *f = nullptr;
  for (auto prev : set) {
    if (current.function_template && prev != instance)
      continue;
    if (prev == target && !prev->explicit_specialization) {
      // [temp.expl.spec] This declaration supplies its own body,
      // attributes and constexpr/inline status. The primary's parameter
      // defaults still apply at calls selecting the specialization.
      ctx.delayed.erase(prev);
      ctx.exception_conditions.erase(prev);
      current.first_declaration = prev->first_declaration;
      for (size_t i = 0; i < current.params.size(); ++i) {
        auto old = prev->params[i];
        auto parameter = current.params[i];
        parameter->init = old->init;
        if (old->pending_default) {
          parameter->pending_default = true;
          ctx.default_initializers.emplace(parameter,
                                           ctx.default_initializers.at(old));
        }
      }
      f = prev;
      *f = std::move(current);
      break;
    }
    if (current.owner && prev->owner != current.owner)
      continue;
    // The owner already identifies a class specialization. A definition
    // outside the class can omit the static, access and virtual specifiers
    // encoded in its declaration's decorated name. Compare the signature
    // below before adopting that name.
    bool ordinary_member = (external_member || spec.friend_decl) &&
                           current.owner && !current.function_template &&
                           !prev->function_template && !current.constrained &&
                           !prev->constrained;
    if (!ordinary_member &&
        (current.instantiated || prev->instantiated ||
         current.explicit_specialization || prev->explicit_specialization) &&
        prev->symbol != current.symbol)
      continue;
    if (current.owner && prev->owner == current.owner &&
        prev->explicit_object() != current.explicit_object()) {
      // [basic.scope.scope] Compare the non-object lists first. The
      // object of a member without a ref-qualifier corresponds to both
      // reference categories of the same cv-qualified type.
      auto &implicit = current.explicit_object() ? *prev : current;
      auto &other = current.explicit_object() ? current : *prev;
      if (implicit.variadic == other.variadic &&
          std::ranges::equal(implicit.params, other.non_object_parameters(),
                             [](auto x, auto y) {
                               return x->type->plain == y->type->plain;
                             })) {
        auto t = other.params.front()->type;
        auto object_type = t->ref() ? t->elem : t->plain;
        auto implicit_type = ty.qualify(current.owner->type, implicit.is_const,
                                        implicit.is_volatile);
        if (implicit.is_static || (object_type == implicit_type &&
                                   (implicit.ref_qualifier == K::Void ||
                                    t->k == implicit.ref_qualifier)))
          diagnostic(d.loc,
                     "conflicting object parameters for '" + current.name + "'",
                     "E.object.conflict");
      }
      continue;
    }
    if (!d.matches_parameters(*prev))
      continue;
    // An out-of-class template definition may arrive after a member
    // has been explicitly specialized. It still defines other instances.
    if (external_member && current.instantiated &&
        prev->explicit_specialization && prev->is_const == current.is_const &&
        prev->is_volatile == current.is_volatile &&
        prev->ref_qualifier == current.ref_qualifier) {
      if (!take(";")) {
        skip_ctor_initializers();
        if (is("try"))
          skip_statement();
        else
          group("{", "}");
      }
      return prev;
    }
    if (current.owner && prev->is_static != current.is_static &&
        !(current.owner->complete && d.name.contains("::")))
      diagnostic(d.loc,
                 "static and non-static members cannot differ only in their "
                 "object parameters",
                 "E.object.conflict");
    if (prev->is_const != current.is_const ||
        prev->is_volatile != current.is_volatile)
      continue;
    if (prev->ref_qualifier != current.ref_qualifier) {
      if (prev->ref_qualifier == K::Void || current.ref_qualifier == K::Void)
        diagnostic(d.loc,
                   "cannot mix ref-qualified and unqualified member overloads",
                   "E.class.ref");
      continue;
    }
    if (current.owner && (prev->ctor != ctor || prev->dtor != dtor))
      diagnostic(d.loc, "a constructor or destructor cannot have a return type",
                 "E.member.definition");
    if (ctx.modules && !block && !current.owner && !current.instantiated &&
        !prev->instantiated && !current.explicit_specialization)
      same_module_entity(current.name, prev->name, ctx.global_attachment(*prev),
                         d.loc);
    if (exporting && !owner && !friend_class && !prev->exported)
      diagnostic(d.loc, "export follows non-exported function declaration",
                 "E.module.redeclaration");
    if (prev->vector_call != current.vector_call) {
      // The declaration supplies the convention on an out-of-line
      // member definition that omits the modifier.
      if (current.owner && current.owner->complete && d.name.contains("::") &&
          prev->vector_call && !d.named_signature) {
        current.vector_call = true;
      } else
        diagnostic(d.loc,
                   "conflicting calling convention for '" + current.name + "'",
                   "E.windows.vectorcall");
    }
    if (prev->result != current.result || prev->constant != current.constant ||
        prev->immediate != current.immediate)
      diagnostic(d.loc, "conflicting declaration of '" + current.name + "'");
    for (size_t i = 0; i < current.params.size(); ++i) {
      auto parameter = current.params[i];
      if (parameter->indeterminate && !prev->params[i]->indeterminate)
        diagnostic(
            parameter->loc,
            "indeterminate must appear on the first declaration of a parameter",
            "E.attribute.indeterminate");
      parameter->indeterminate = prev->params[i]->indeterminate;
    }
    if (current.no_return && !prev->no_return)
      diagnostic(no_return,
                 "noreturn must appear on the first declaration of '" +
                     current.name + "'",
                 "E.attribute.noreturn");
    current.no_return = prev->no_return;
    current.no_inline |= prev->no_inline;
    if (prev->literal_max && current.literal_max &&
        prev->literal_max != current.literal_max)
      diagnostic(d.loc, "conflicting literal_max attributes",
                 "E.literal.limit");
    if (current.literal_max)
      prev->literal_max = current.literal_max;
    else
      current.literal_max = prev->literal_max;
    if (current.owner && current.owner->complete && d.name.contains("::")) {
      // The declaration supplies the access, storage and virtual
      // specifiers encoded in a Microsoft member function name.
      current.symbol = prev->symbol;
      current.access = prev->access;
      current.is_static = prev->is_static;
      current.is_virtual = prev->is_virtual;
      current.is_final = prev->is_final;
      current.is_override = prev->is_override;
      current.vslot = prev->vslot;
      current.explicit_ctor = prev->explicit_ctor;
      current.weak =
          !current.local &&
          (current.inline_decl || prev->inline_decl || current.instantiated);
      if (dtor && !current.explicit_noexcept)
        current.no_throw = prev->no_throw;
    }
    if (storage_operator && current.c_link && !prev->c_link)
      diagnostic(d.loc,
                 "incompatible language linkage for '" + current.name + "'",
                 "E.allocation.scope");
    if (!owner && linkage_spec && prev->c_link != current.c_link)
      diagnostic(d.loc,
                 "conflicting language linkage for '" + current.name + "'",
                 "E.linkage.language");
    if (!owner && spec.is_static && !prev->local)
      diagnostic(d.loc,
                 "static follows an external declaration of '" + current.name +
                     "'",
                 "E.linkage.storage");
    // The two written specifications were checked when the templates
    // merged. Keep an evaluated result, but bind a pending condition
    // in the definition's scope (its parameters may have been renamed).
    if (current.function_template && prev == instance && prev->pattern &&
        !prev->defined && !prev->explicit_specialization && !target) {
      if (!ctx.exception_conditions.contains(prev)) {
        current.no_throw = prev->no_throw;
        delayed_spec.reset();
      } else if (!delayed_spec)
        ctx.exception_conditions.erase(prev);
    } else if (prev->no_throw != current.no_throw)
      diagnostic(d.loc,
                 "incompatible exception specification for '" + current.name +
                     "'",
                 "E.except.spec");
    if (is("=") && is("delete", 1))
      diagnostic(d.loc, "deleted definition must be the first declaration",
                 "E.delete.redeclaration");
    if (defined && prev->defined) {
      // Target headers supply weak defaults for replaceable functions.
      // A user definition takes precedence in either order.
      bool debugger = current.name == "std::is_debugger_present" &&
                      current.params.empty() && current.result == ty[K::Bool];
      bool backend = current.name ==
                         "std::execution::parallel_scheduler_replacement::"
                         "query_parallel_scheduler_backend" &&
                     current.params.empty() && ctx.opt.dialect.year >= 26;
      const char *header = backend    ? "__cf/exec_pool"
                           : debugger ? "debugging"
                                      : "new";
      auto fallback = [&](const Function &op) {
        return !ctx.opt.resources.empty() &&
               fs::path(op.loc.file.str()) ==
                   (ctx.opt.resources / "c++/include" / header)
                       .lexically_normal();
      };
      bool placement = current.params.size() == 2 &&
                       current.params.back()->type == ty.ptr(ty[K::Void]);
      if ((!storage_operator && !debugger && !backend) || owner || placement ||
          fallback(*prev) == fallback(current))
        diagnostic(d.loc, "redefinition of function '" + current.name + "'");
      if (fallback(current)) {
        group("{", "}");
        return prev;
      }
    }
    for (size_t i = 0; !block && i < d.params.size(); ++i) {
      auto old = prev->params[i];
      auto now = d.params[i];
      if (old->has_initializer() && now->has_initializer()) {
        // The template itself already merged these defaults. Replaying a
        // definition for an earlier specialization sees the same one again.
        if (current.function_template && prev->pattern && !prev->defined)
          continue;
        diagnostic(d.loc, "duplicate default argument");
      }
      if (now->has_initializer()) {
        // [dcl.fct.default] A definition outside the class cannot turn
        // a constructor into a default, copy or move constructor.
        if (current.ctor && !current.function_template) {
          auto first = d.params.front()->type;
          if (i == 0 || (i == 1 && first->ref() &&
                         first->elem->plain == current.owner->type))
            diagnostic(now->loc,
                       "default argument would introduce a special member",
                       "E.param.default");
        }
        std::swap(old, now);
      }
      now->init = old->init;
      if (old->pending_default) {
        now->pending_default = true;
        ctx.default_initializers.emplace(now, ctx.default_initializers.at(old));
      }
    }
    // A matching namespace declaration makes the function visible
    // to ordinary lookup even when its definition was a hidden friend.
    if (!block)
      prev->block_only = false;
    if (!block && current.hidden_in.empty())
      prev->hidden_in.clear();
    else if (friend_class && !prev->hidden_in.empty())
      prev->hidden_in.push_back(friend_class);
    current.hidden_in = prev->hidden_in;
    merge_contracts(current, *prev);
    f = prev;
    current.exported = prev->exported;
    current.body_use = prev->body_use;
    current.instantiation = prev->instantiation;
    current.inline_decl |= prev->inline_decl;
    current.declared_at = prev->declared_at;
    current.first_declaration = prev->first_declaration;
    if (prev->c_link && !current.c_link) {
      current.c_link = true;
      current.symbol = prev->symbol;
    }
    if (defined)
      *f = std::move(current);
    break;
  }
  bool redeclared = f != nullptr;
  // A definition in a later module unit can replace a declaration in
  // place. finish_import only sees new entries. Keep a strong definition
  // in its provider object when replaying that unit for a client.
  if (redeclared && defined && module_scope &&
      !module_scope->local_suffix.empty() && !f->weak && !f->local)
    f->imported = true;
  if (!f) {
    if (current.contracts && is("=") && is("default", 1))
      diagnostic(d.loc,
                 "contract specifiers on a function defaulted on "
                 "its first declaration",
                 "E.contract.function");
    if (current.owner && current.owner->complete && d.name.contains("::") &&
        (!current.instantiated || external_member || spec.friend_decl))
      diagnostic(d.loc, "no matching declaration for '" + d.name + "'",
                 "E.member.definition");
    if ((current.c_link && std::ranges::any_of(set, &Function::c_link)) ||
        (!set.empty() && current.name == "main"))
      diagnostic(d.loc, "function cannot be overloaded");
    f = ctx.introduce_function(std::move(current));
  }
  // A qualified definition acquires static member status from the
  // declaration it matches, so validate the format indices here.
  spec.attrs.check_formats(*f);
  d.attrs.check_formats(*f);
  trailing_attrs.check_formats(*f);
  ctx.check_c_name(*f, defined, d.loc);
  auto dll = member_dll(f->owner, spec.dll, d.loc);
  // Imported inline bodies remain available for constant evaluation.
  // An out-of-line call still goes through the DLL's import slot.
  if (!f->immediate && !(is("=") && (is("default", 1) || is("delete", 1)))) {
    auto prior = dll == DllStorage::Import && f->c_link
                     ? ctx.c_functions.at(unqualified(f->name))
                     : f;
    ctx.dll_linkage(f->symbol, dll, d.loc,
                    (defined || prior->defined) &&
                        !(prior->inline_decl && prior->weak),
                    f->local);
  }
  if (pending)
    ctx.member_constraints.insert_or_assign(f, std::move(*pending));
  if (delayed_spec)
    ctx.exception_conditions.insert_or_assign(f, std::move(*delayed_spec));
  if (!block) {
    check_default_order(f->params, d.params);
    publish(f->name, nullptr, nullptr, f);
  }
  if (friend_class && spec.friend_decl) {
    require_access(*f, d.loc, f->owner);
    friend_class->friend_functions.insert(f);
  }
  if (f->function_template && !f->explicit_specialization)
    ctx.instantiated[specialization] = f;
  if (!function_annotations.empty()) {
    if ((spec.friend_decl && !defined) || block || d.name.contains("::"))
      diagnostic(d.loc, "annotation cannot apply to this declaration",
                 "E.annotation");
    attach_annotations(function_annotations, nullptr, f);
  }
  if (ctx.reflections && !ctx.reflections->parameter_annotations.empty()) {
    auto &store = *ctx.reflections;
    for (size_t i = 0; i < d.params.size(); ++i) {
      auto v = d.params[i];
      auto saved = store.parameter_annotations.extract(v);
      if (!saved)
        continue;
      if ((spec.friend_decl && !defined) || block || d.name.contains("::"))
        diagnostic(v->loc, "annotation cannot apply to this parameter",
                   "E.annotation");
      auto id = store.parameter(store.function(f), i);
      auto &items = store.annotations[id];
      auto first = items.size();
      store.annotate(id, saved.mapped());
      if (defined) {
        auto &vars = store.annotations[store.variable(v, f)];
        vars.insert(vars.end(), items.begin() + first, items.end());
      }
    }
  }
  if (f->contracts) {
    // A friend can redeclare a namespace function. Only extend a
    // predicate's class lookup environment in its original class.
    if (declaring_class && !declaring_class->complete &&
        f->contracts->scope.owner == declaring_class)
      class_contracts.push_back(f);
    else if (!f->instantiated)
      check_contracts(*f);
  }
  if (another || take(";"))
    return f;
  f->defined = true;
  if (take("=")) {
    if (take("0")) {
      if (!owner)
        diagnostic(d.loc, "pure specifier requires virtual member",
                   "E.virtual.member");
      f->pure = true;
      f->defined = false;
    } else if (take("__builtin_cfcpp_source_location")) {
      if (!owner || owner->name != "std::source_location" || !f->is_static ||
          !f->immediate || !f->no_throw || f->result != owner->type ||
          !f->params.empty() || f->variadic)
        diagnostic(f->loc, "invalid source location intrinsic",
                   "E.builtin.signature");
      f->source_location = true;
    } else if (take("delete")) {
      f->is_deleted = true;
      f->weak = !f->local;
      if (take("(")) {
        if (ctx.opt.dialect.year < 26)
          diagnostic(d.loc, "a deleted function message requires C++26",
                     "E.delete.version");
        f->deletion_message = unevaluated_string();
        need(")");
      }
    } else if (take("default")) {
      if (std::ranges::any_of(f->params,
                              [](auto p) { return p->has_initializer(); }))
        diagnostic(d.loc, "defaulted function cannot have default arguments",
                   "E.member.defaulted");
      f->defaulted = true;
      f->defaulted_late = redeclared;
      if (f->name.ends_with("operator<=>") || f->name.ends_with("operator=="))
        declare_comparison(f);
      else if (!ctor && !dtor && !transfer_member(*f))
        diagnostic(d.loc, "unsupported defaulted member");
      else if (f->variadic) {
        // [dcl.fct.def.default] The extra ellipsis changes the function
        // type. A special member defaulted on its first declaration is
        // defined as deleted under N4861, N4950 and N5050.
        if (redeclared || !ctor || (!f->params.empty() && !transfer_member(*f)))
          diagnostic(d.loc, "variadic function cannot be defaulted here",
                     "E.member.defaulted");
        f->is_deleted = true;
      } else if (transfer_member(*f)) {
        if (!f->non_object_parameters().front()->type->ref())
          diagnostic(d.loc,
                     "defaulted assignment requires a reference parameter",
                     "E.member.defaulted");
        if (f->defaulted_late) {
          auto plan = declared_transfer(*f);
          if (plan.deleted)
            diagnostic(d.loc, "defaulted definition would be deleted",
                       "E.member.defaulted");
          require_body(f, d.loc);
        } else {
          // The subobject functions can themselves have dependent bodies.
          // Request the memberwise definition on use.
          f->constant = true;
        }
      } else if (ctor && (!f->params.empty() || f->variadic)) {
        diagnostic(d.loc, "only a special member can be defaulted",
                   "E.member.defaulted");
      } else if (f->defaulted_late && f->owner && f->owner->complete) {
        auto &op = ctor ? f->owner->default_ctor : f->owner->destructor;
        if (op.deleted_if_defaulted)
          diagnostic(d.loc, "defaulted definition would be deleted",
                     "E.member.defaulted");
        // [dcl.fct.def.default] Define it here. The ordinary body path
        // builds base and member initializers and checks destructors.
        Tokens body{{Kind::Punct, "{", d.loc}, {Kind::Punct, "}", d.loc}};
        ctx.delayed.insert_or_assign(f, DelayedBody{std::move(body), scopes, ns,
                                                    f->owner, template_depth});
        require_body(f, d.loc);
      } else if (ctor && owner && !owner->complete)
        deferred.emplace_back(
            f, Tokens{{Kind::Punct, "{", d.loc}, {Kind::Punct, "}", d.loc}});
      else
        f->body = ctx.make(N::Block, d.loc);
    } else
      error("expected default or delete");
    if (!f->pure || !is(","))
      need(";");
    return f;
  }
  if ((declaring_class && !declaring_class->complete) || f->instantiated ||
      (f->weak && peek().library_body && !f->body_requested() &&
       !f->is_virtual && !f->dtor && !storage_operator)) {
    size_t start = pos;
    skip_ctor_initializers();
    if (is("try"))
      skip_statement();
    else
      group("{", "}");
    Tokens body(tokens.begin() + start, tokens.begin() + pos);
    // A function template specialization has its own parser. Only the
    // parser reading the class definition drains the local deferred list.
    if (declaring_class && !declaring_class->complete &&
        !instantiating_function)
      deferred.emplace_back(f, std::move(body));
    else
      ctx.delayed.emplace(f, DelayedBody{std::move(body), scopes, ns,
                                         declaring_class, template_depth});
  } else
    function_body(f);
  // An out-of-class definition can follow its first use. Unlike inline
  // members it is installed after record_body has processed the vtable.
  if (external_member && (f->is_virtual || f->body_requested()))
    schedule_member(f, d.loc);
  return f;
}
void Parser::skip_ctor_initializers() {
  if (take(":")) {
    do {
      if (is("decltype")) {
        pop();
        group("(", ")");
        if (take("::")) {
          take("template");
          qualified_id();
        }
      } else if (is("[:") ||
                 ((is("typename") || is("template")) && is("[:", 1)) ||
                 (is("typename") && is("template", 1) && is("[:", 2))) {
        take("typename");
        take("template");
        group("[:", ":]");
        if (is("<"))
          template_args();
        if (take("::")) {
          take("template");
          qualified_id();
        }
      } else {
        qualified_id();
      }
      if (is("<"))
        template_args();
      if (is("{"))
        group("{", "}");
      else
        group("(", ")");
      // [temp.variadic] A base initializer can expand both class and
      // constructor template packs. Preserve the ellipsis in the saved
      // definition until both sets of arguments are bound.
      take("...");
    } while (take(","));
  }
}
namespace {
// A first-declaration defaulted constructor can be constexpr even when
// its implicit base or member initialization cannot be constant-evaluated.
// In a discarded statement the latter needs no constructor definition.
// An explicit member initializer has its own definition and lookup rules.
bool runtime_default_initializer(Record *record) {
  vector<Record *> pending{record};
  std::unordered_set<Record *> visited;
  while (!pending.empty()) {
    auto current = pending.back();
    pending.pop_back();
    if (current->is_union || !visited.insert(current).second)
      continue;
    for (auto field : current->fields) {
      if (field->has_initializer() ||
          (field->is_virtual_base && current->abstract))
        continue;
      auto t = field->type;
      while (t->array())
        t = t->elem;
      if (!t->object())
        continue;
      auto ctor = t->record->default_ctor.method;
      if (!ctor || ctor->defaulted_first())
        pending.push_back(t->record);
      else if (!ctor->constant)
        return true;
    }
  }
  return false;
}
} // namespace

// [temp.inst] Installing a virtual definition is not a call. Keep it
// available for the vtable at the final point of instantiation, without
// precluding an intervening explicit specialization of the member.
void Parser::schedule_member(Function *f, const Loc &loc) {
  // Selecting a nested class's deleting destructor can request the
  // virtual body while enclosing classes are still being defined.
  // Their later members must be visible in the complete-class context.
  if (ctx.pending_bodies && f->owner)
    for (auto outer = f->owner->enclosing; outer; outer = outer->enclosing)
      if (!outer->complete) {
        ctx.pending_bodies->push_back(f);
        return;
      }
  auto queue = ctx.deferred_instantiations;
  // Constant evaluation can dispatch through a base before the end of
  // the unit. Keep constexpr overriders available to its virtual tables.
  if (queue && f->is_virtual && f->instantiated && !f->constant &&
      !f->immediate && !f->explicit_specialization &&
      f->instantiation == Instantiation::Implicit && !f->body &&
      ctx.delayed.contains(f)) {
    queue->virtuals.push_back({f, loc, ctx.observations.cause, queue->active});
    return;
  }
  require_body(f, loc);
}

void Parser::require_body(Function *f, const Loc &use) {
  if (!f)
    return;
  is_noexcept(f);
  check_contracts(*f);
  if (f->body)
    return;
  // [basic.def.odr, temp.inst] A discarded use need not instantiate a
  // definition. Virtual table emission is scheduled separately.
  if (discarded_use && (f->instantiated || f->defaulted_first()) &&
      !f->result->placeholder() && !f->immediate &&
      (!f->constant || (f->ctor && f->defaulted_first() &&
                        runtime_default_initializer(f->owner))))
    return;
  // [temp.explicit] An extern declaration can still need the definition
  // of an inline function, or the deduction of its return type.
  if (f->instantiation == Instantiation::Declaration && !f->inline_decl &&
      !f->result->placeholder())
    return;
  // [dcl.fct.default, temp.inst] Check the declared conversion, access
  // and exception specification now. A runtime specialization used only
  // by a default argument needs its body when the argument is supplied.
  // Deduced return types and constant evaluation still need definitions.
  if (checking_default && f->instantiated && !f->constant && !f->immediate &&
      !f->result->placeholder() && !f->explicit_specialization &&
      f->instantiation == Instantiation::Implicit) {
    checking_default->emplace_back(f, use);
    return;
  }
  // A call or address can precede a deferred library definition. In a
  // class, an inline static initializer can also precede installation
  // of the saved definition environments by record_body.
  auto request = [&] {
    if (!fn || !fn->instantiated)
      f->body_use = Function::BodyUse::Direct;
    else if (!f->body_requested())
      f->body_use = Function::BodyUse::InInstantiation;
  };
  if (ctx.pending_bodies && f->instantiated && f->owner &&
      !f->owner->complete && !f->result->placeholder() && f->defined) {
    request();
    ctx.pending_bodies->push_back(f);
    return;
  }
  // A defaulted operation may be called directly (including a qualified
  // base call or a pointer to member) rather than as a transfer expression.
  // Arrange for its member operations to be emitted in either case.
  if (f->defaulted && transfer_member(*f) && f->owner->complete) {
    if (!f->is_deleted) {
      auto plan = declared_transfer(*f);
      f->body = ctx.make(N::Block, f->loc);
      if (!plan.trivial)
        require_transfer_parts(f->owner->type, !f->ctor, plan, use, f->body);
    }
    return;
  }
  if (!ctx.delayed.contains(f)) {
    if ((f->owner && !f->owner->complete) ||
        (!f->defined && (f->owner || !f->instantiated)))
      request();
    return;
  }
  const auto &pending = ctx.delayed.at(f);
  // A constexpr member can be used only for cleanup in a runtime
  // constructor. Its class arguments may still be forward declarations.
  // Keep immediate uses and deduced return types eager. Constant
  // evaluation can demand a queued body before the final point.
  auto incomplete_argument = [&] {
    if (!fn || fn->constant)
      return false;
    auto unready = [&](Ty t) {
      if (!t || !t->object() || !t->incomplete())
        return false;
      auto binding = ctx.pending_classes.find(t->plain);
      return !ctx.pending_member_classes.contains(t->plain) &&
             (binding == ctx.pending_classes.end() ||
              binding->second.pattern->forward);
    };
    for (auto r = f->owner; r; r = r->enclosing) {
      auto it = ctx.instances.find(r->type);
      if (it != ctx.instances.end())
        for (auto &arg : it->second.args)
          if (unready(arg.type))
            return true;
    }
    if (f->function_template && f->pattern && !pending.scopes.empty()) {
      auto &names = pending.scopes.back().names;
      for (auto &param : f->pattern->params) {
        auto it = names.find(param.name);
        if (param.type && it != names.end() && unready(it->second))
          return true;
      }
    }
    return false;
  };
  // [temp.point, temp.inst] The signature and overload choice are fixed
  // at the call. An implicitly instantiated runtime definition can use
  // the final instantiation point in this unit. A dependent call can
  // require a specialization that is incomplete even when every argument
  // of the outer function and enclosing class is already complete.
  // Record the use now so a later explicit specialization is still late.
  if (ctx.deferred_instantiations && f->instantiated &&
      (!f->constant || incomplete_argument()) && !f->immediate &&
      !f->explicit_specialization &&
      f->instantiation == Instantiation::Implicit &&
      !f->result->placeholder() &&
      (pending.semantic_def || !pending.tokens.empty())) {
    request();
    ctx.deferred_instantiations->request(f, use, ctx.observations.cause);
    return;
  }
  SemanticEvent demand(ctx, f->instantiated ? "template.body" : "", "temp.inst",
                       use, f->pattern ? f->pattern : pending.semantic_def);
  if (demand) {
    demand.entity(f);
    demand.row()["function"] = f->name;
    demand.row()["declaration"] = f->loc.json();
  }
  if (pending.tokens.empty() && !pending.semantic_def) {
    demand.finish("deferred");
    request();
    return;
  }
  auto saved = std::move(ctx.delayed.at(f));
  ctx.delayed.erase(f); // recursive calls see the existing declaration
  Parser p(ctx, std::move(saved.tokens));
  p.ns = std::move(saved.ns);
  p.owner = saved.owner;
  p.scopes = std::move(saved.scopes);
  p.template_depth = std::max(saved.depth, template_depth);
  p.discarded_use =
      discarded_use && fn && f->owner && f->owner->enclosing_function == fn;
  if (!f->instantiated && module_scope && module_scope->interface &&
      !module_scope->private_fragment &&
      f->name.starts_with(module_scope->prefix + "::"))
    p.module_scope = module_scope;
  // An eagerly instantiated definition (e.g. for return type deduction)
  // can request a runtime definition that outlives this call stack.
  // Save the enclosing uses for diagnostics at the final point.
  auto queue = f->instantiated ? ctx.deferred_instantiations : nullptr;
  if (queue)
    queue->active.emplace_back(f, use);
  struct PopCaller {
    Context::DeferredInstantiations *queue;
    ~PopCaller() {
      if (queue)
        queue->active.pop_back();
    }
  } pop_caller{queue};
  try {
    if (saved.semantic_def) {
      p.instantiate_semantic_body(*f, saved);
      demand.finish("instantiated");
      return;
    }
    if ((f->pattern &&
         std::ranges::any_of(f->pattern->params, &TemplateParam::pack)) ||
        std::ranges::any_of(p.scopes,
                            [](const auto &s) { return !s.packs.empty(); }))
      p.expand_packs();
    p.function_body(f);
    if (!p.done())
      p.error("trailing tokens after function definition");
    demand.finish("instantiated");
  } catch (Error &ex) {
    demand.reject(ex);
    if (f->instantiated)
      note_instantiation(ex, ctx.opt, use, f->name);
    throw;
  }
}
void Parser::complete_signature(Function *f) {
  complete_class(f->result, f->loc);
  CallingConvention abi{ctx.opt.target};
  for (auto v : f->params) {
    complete_class(v->type, v->loc);
    // [expr.call] Access belongs to the calling full-expression. The
    // definition can be emitted independently of every caller, so the
    // ABI owner still needs the destructor and its subobject cleanups.
    if (abi.owns_parameter(v->type))
      require_destructor(v->type, v->loc, /*check_access=*/false);
  }
}

void Parser::function_body(Function *f) {
  complete_signature(f);
  auto old_fn = fn;
  auto old_self = self;
  fn = f;
  StatementContext body_context{statements};
  // [stmt.if] A lambda in a class template, default argument or
  // exception specification can be instantiated without an enclosing
  // function. The opening brace retains the lexical template context
  // even when operator() has a synthesized declarator.
  for (auto host = f; host;
       host = host->owner ? host->owner->enclosing_function : nullptr) {
    if (host->explicit_specialization)
      break;
    if (host->instantiated ||
        (host->owner && host->owner->lambda &&
         !host->owner->enclosing_function && peek().lookup_epoch)) {
      body_context.templated = true;
      break;
    }
  }
  auto enclosing_ns = ns;
  if (!f->owner && !friend_class && f->name.contains("::")) {
    auto declared_in = scope_of(f->name);
    if (ctx.namespaces.contains(declared_in))
      ns = declared_in;
  }
  if (f->result->placeholder())
    f->return_pattern = f->result;
  local_static_index = 0;
  push();
  self = nullptr;
  if (f->implicit_object()) {
    auto t = ty.ptr(ty.qualify(f->owner->type, f->is_const, f->is_volatile));
    self = f->self = ctx.variable("this", t, f->loc, Storage::Parameter);
  }
  for (auto v : f->params)
    declare(v);
  Map<Expr> init;
  Expr delegate = nullptr;
  Loc delegate_loc;
  Loc function_try = is("try") ? pop().loc : Loc{};
  if (f->ctor) {
    if (take(":")) {
      do {
        auto id = peek();
        Ty selected = nullptr;
        string name;
        if (is("decltype")) {
          Ty t = decltype_specifier();
          complete_class(t, id.loc);
          if (take("::")) {
            if (!t->object() && t->k != K::Enum)
              diagnostic(id.loc,
                         "decltype does not name a class or enumeration",
                         "E.type.decltype");
            name = qualified_id(false, nullptr, nullptr, nullptr, 0,
                                "::" + t->plain->name);
          } else {
            selected = t;
            name = t->plain->name;
          }
        } else if (is("[:") ||
                   ((is("typename") || is("template")) && is("[:", 1)) ||
                   (is("typename") && is("template", 1) && is("[:", 2))) {
          bool had_typename = take("typename");
          bool had_template = take("template");
          auto sid = splice();
          auto &r = reflections(ctx).get(sid, id.loc);
          if (r.kind == Entity::Template &&
              (r.pattern->record || r.pattern->alias)) {
            if (!is("<"))
              diagnostic(id.loc, "splice does not designate a type",
                         "E.splice.type");
            selected = template_type("::" + r.name, id.loc);
          } else if (r.represents_type()) {
            if (had_template)
              diagnostic(id.loc, "template splice requires a template",
                         "E.splice.template");
            selected = r.type;
          } else if (r.kind == Entity::Namespace && !had_typename &&
                     !had_template && is("::")) {
            selected = nullptr;
          } else {
            diagnostic(id.loc, "splice does not designate a type",
                       "E.splice.type");
          }
          if (selected && selected->object())
            complete_class(selected, id.loc);
          if (take("::")) {
            string prefix = selected ? "::" + selected->plain->name
                                     : (r.name.empty() ? "::" : "::" + r.name);
            selected = nullptr;
            name = qualified_id(false, nullptr, nullptr, nullptr, 0, prefix);
          } else {
            name = selected->plain->name;
          }
        } else {
          name = qualified_id();
        }
        auto field = selected ? nullptr : lookup_field(f->owner, name, id.loc);
        if (selected || is("<") || !field) {
          if (!selected)
            selected =
                is("<") ? template_type(name, id.loc) : lookup_type(name);
          if (selected && selected->plain == f->owner->type) {
            // [class.base.init] A delegating constructor initializes the
            // complete object and cannot have other mem-initializers.
            delegate = initializer(selected->plain, true);
            if (!init.empty() || is(","))
              diagnostic(
                  id.loc,
                  "a delegating initializer must be the only initializer",
                  "E.class.delegate");
            delegate_loc = id.loc;
            break;
          }
          // A direct or virtual base can be named by a typedef, a qualified
          // template-id or the injected class name of the specialization.
          for (auto base : f->owner->fields) {
            if (!base->is_base)
              continue;
            if ((selected && selected->plain == base->type->plain) ||
                (!selected && base->name.starts_with(name + "<"))) {
              if (field && field != base)
                diagnostic(id.loc, "ambiguous base initializer",
                           "E.class.ambiguous");
              field = base;
            }
          }
        }
        if (!field || init.contains(field->name))
          diagnostic(id.loc,
                     "unknown or duplicate member initializer '" + name + "'");
        if (f->owner->is_union && !f->owner->has_anonymous_struct &&
            !init.empty())
          diagnostic(id.loc, "only one union member can be initialized",
                     "E.union.initializer");
        auto saved_base = initializing_base;
        if (field->is_base)
          initializing_base = field->type->record;
        auto value = initializer(field->type, true);
        if (f->owner->has_anonymous_struct)
          init[field->name] = value;
        else if (auto holder = f->owner->anonymous_holder(field->name)) {
          if (init.contains(holder->name))
            diagnostic(id.loc,
                       "only one anonymous union member can be initialized",
                       "E.union.initializer");
          auto inner = ctx.make(N::Init, id.loc, holder->type, {value});
          inner->var = field;
          init[holder->name] = inner;
        } else
          init[field->name] = value;
        initializing_base = saved_base;
      } while (take(","));
      // A nameless struct has one physical slot. A mem-initializer can
      // name each of its injected fields independently, in any order.
      if (f->owner->has_anonymous_struct) {
        auto group = [&](auto &&visit, Record *r, Variable *holder) -> void {
          Variable *active = nullptr;
          for (auto field : r->fields) {
            if (field->injects_members())
              visit(visit, field->type->record, field);
            if (!init.contains(field->name))
              continue;
            if (active && r->is_union)
              diagnostic(init.at(field->name)->loc,
                         "only one union member can be initialized",
                         "E.union.initializer");
            active = field;
          }
          if (!active || !holder)
            return;
          Args args;
          auto loc = init.at(active->name)->loc;
          for (auto field : r->fields) {
            if (r->is_union && field != active)
              continue;
            auto value = init.contains(field->name)
                             ? init.at(field->name)
                             : member_default(field, loc);
            if (!value)
              value = default_initialize(field->type, loc);
            check_member_binding(field, value, loc);
            args.push_back(value);
          }
          auto inner =
              ctx.make(N::Init, loc, r->type, std::move(args), "default");
          if (r->is_union)
            inner->var = active;
          init[holder->name] = inner;
        };
        group(group, f->owner, nullptr);
      }
    }
  }
  auto prelude = member_prelude(f, init, delegate, delegate_loc);
  Expr protected_body;
  if (function_try) {
    auto attempt = try_block(function_try);
    f->body = ctx.make(N::Block, f->loc, nullptr, {attempt});
    protected_body = attempt->arg();
  } else
    protected_body = f->body = compound(false);
  body_context.check_labels(*f);
  if (f->coroutine)
    complete_coroutine(f);
  // [except.pre] The ctor-initializer is protected by the same
  // handlers as the compound-statement.
  protected_body->children.insert(protected_body->children.begin(),
                                  prelude.begin(), prelude.end());
  finish_function_body(f, f->pattern);
  leave();
  ns = std::move(enclosing_ns);
  fn = old_fn;
  self = old_self;
}

void Parser::finish_function_body(Function *f, const Template *pattern) {
  if (f->result->placeholder()) {
    if (f->result->k != K::Auto)
      diagnostic(f->loc, "cannot deduce return type from an empty return",
                 "E.deduction.return");
    f->result = ty[K::Void];
    constrain_deduction(f->return_constraint, f->return_pattern, f->result,
                        f->loc);
  }
  if (f->owner && !f->owner->lambda && f->owner->enclosing_function)
    check_local_class_uses(f->body, f->result, true);
  check_immediate_signature(ctx, *f);
  check_contracts(*f);
  resolve_immediate(ctx, f->body, f);
  if (f->instantiated && pattern && pattern->interface_template &&
      pattern->name.starts_with("__cf_module_")) {
    auto sep = pattern->name.find("::");
    if (sep != string::npos)
      check_body_exposure(f->loc, f->body, false, f,
                          string_view(pattern->name).substr(0, sep));
  } else if (module_scope && module_scope->interface &&
             !module_scope->private_fragment && !f->unit_local() &&
             !f->instantiated && !f->name.contains("__anonymous") &&
             f->name.starts_with(module_scope->prefix + "::")) {
    bool is_inline =
        f->inline_decl || f->constant || f->immediate || (f->owner && f->weak);
    if (is_inline && !(f->owner && f->owner->type->unit_local))
      check_body_exposure(f->loc, f->body, false, f);
  }
}
} // namespace cf::front
