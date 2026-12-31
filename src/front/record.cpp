#include "front/allocation.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/odr.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
Record &Context::new_record(const string &name, const Loc &loc) {
  auto &record = records.emplace_back(name, loc);
  record.type = types.add({K::Record, name});
  record.type->record = &record;
  return record;
}
namespace {
string record_namespace(const Record *r) {
  while (r->enclosing)
    r = r->enclosing;
  return scope_of(r->name);
}

struct TypeNamespace {
  string &current;
  std::optional<string> previous;
  void enter(string target) {
    if (current != target)
      previous = std::exchange(current, std::move(target));
  }
  ~TypeNamespace() {
    if (previous)
      current = std::move(*previous);
  }
};
} // namespace

Ty Parser::record(SpecifierUse use) {
  auto first_token = pos;
  auto key = pop();
  Spec spec;
  attributes(&spec.attrs);
  while (is("alignas") || (is("__declspec") && ctx.opt.target.windows_x64())) {
    if (is("alignas")) {
      auto at = pop().loc;
      spec.aligned = true;
      spec.align = std::max(spec.align, alignment_specifier(at));
    } else
      windows_declspec(spec, true);
    attributes(&spec.attrs);
  }
  // A class-key's attributes belong to the class, independently of
  // the storage or attributes of a following declarator.
  spec.attrs.check(DeclTarget::Record);
  bool aligned = spec.aligned;
  int alignment = spec.align;
  bool unnamed = !peek().id() && !is("::");
  auto values = std::exchange(annotations, {});
  string name = !unnamed ? qualified_id()
                         : "__anonymous_record_" + to_string(ctx.unique++);
  auto full = qualify(name);
  bool via_alias = false;
  Ty t = lookup_type(name, false, nullptr, LookupKind::TypeOnly, &via_alias);
  if (is("<") && !unnamed) {
    auto candidates = type_templates(name, key.loc, LookupKind::TypeOnly);
    if (!candidates.empty() && candidates.front()->alias)
      diagnostic(key.loc, "elaborated type cannot name an alias template",
                 "E.type.elaborated");
    t = template_type(name, key.loc, true, LookupKind::TypeOnly);
    if (!t->object() || t->record->is_union != key.is("union"))
      diagnostic(key.loc, "class key does not match template",
                 "E.type.elaborated");
    if (aligned || spec.intrin_type || spec.novtable ||
        spec.dll != DllStorage::None || !spec.uuid.empty())
      diagnostic(key.loc, "expected a class declaration");
    attach_annotations(values, nullptr, nullptr, t);
    return t;
  }
  // [dcl.typedef] An alias has a defining-type-id. A tag followed by
  // a semicolon here is an elaborated type, not a forward declaration.
  bool define =
      use == SpecifierUse::Declaration ||
      (use == SpecifierUse::Alias && (is("{") || is("final") || is(":")));
  // The definition of a global-module template can have a different
  // lexical prefix from its first declaration. Complete the type already
  // formed for this specialization, including in a replayed class body.
  if (ctx.modules && !fn && !owner && !specialization.empty() &&
      full != specialization &&
      ModuleVisibility::relative(full) ==
          ModuleVisibility::relative(specialization)) {
    auto found = ctx.names.find(specialization);
    if (found != ctx.names.end() && ctx.global_attachment(found->second)) {
      full = specialization;
      t = found->second;
    }
  }
  if (!fn && !owner && !name.contains("::")) {
    auto binding = ctx.declarations.types.find(full);
    if (binding != ctx.declarations.types.end() && !binding->second.epoch) {
      t = ctx.names.at(full);
      if (t->record->is_union != key.is("union"))
        diagnostic(key.loc, "class key does not match friend declaration",
                   "E.friend.type");
      if (!define)
        ctx.declarations.bind(ctx.declarations.types, full, key.loc);
    }
  }
  if (exporting && !owner && define && t && t->name == full &&
      (is("{") || is(";") || is(":") || is("final")) &&
      !ctx.modules->exported_names.contains(full))
    diagnostic(key.loc, "export follows non-exported class declaration",
               "E.module.redeclaration");
  bool class_head = define && (is("{") || is("final") || is(":") || is(";"));
  bool declares = class_head && !name.contains("::");
  bool elaborated = !class_head && !unnamed;
  if (elaborated && t)
    require_type_access(name, key.loc);
  // [dcl.type.elab] A new tag used in a declarator belongs to the
  // nearest enclosing block or namespace, even inside a member list.
  // A stand-alone forward declaration still declares a nested class.
  Scope *block = nullptr;
  if (elaborated && !t &&
      !type_templates(name, key.loc, LookupKind::TypeOnly).empty())
    diagnostic(key.loc, "class template requires template arguments",
               "E.type.elaborated");
  if (elaborated && !t && !name.contains("::")) {
    if (fn) {
      for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
        if (!it->class_scope && !it->parameter_head) {
          block = &*it;
          break;
        }
    } else {
      full = ns.empty() ? name : ns + "::" + name;
      auto binding = ctx.declarations.types.find(full);
      if (binding != ctx.declarations.types.end() && !binding->second.epoch) {
        t = ctx.names.at(full);
        ctx.declarations.bind(ctx.declarations.types, full, key.loc);
      }
    }
  }
  if (aligned && !class_head)
    diagnostic(key.loc, "alignment requires a class declaration",
               "E.align.target");
  if (spec.dll != DllStorage::None && (!class_head || unnamed || fn))
    diagnostic(key.loc, "DLL linkage requires a named non-local class",
               "E.windows.dll");
  if (module_scope && declares)
    check_header_tag(full, key.loc);
  bool same_scope = t && t->name == full;
  if (ctx.modules && t && declares && !fn && !owner)
    same_scope =
        same_module_entity(full, t->name, ctx.global_attachment(t), key.loc);
  // A block declaration can hide an outer class with the same spelling.
  // An elaborated type in an object declaration still finds that class.
  if (!t ||
      (declares && (fn ? !scopes.back().names.contains(name) : !same_scope))) {
    if (!unnamed && (name.starts_with("::") || !scope_of(name).empty()) &&
        (elaborated || specialization.empty()))
      diagnostic(key.loc, "unknown class '" + name + "'", "E.lookup.type");
    // Template keys and member symbols use qualified type names. Keep the
    // injected name intact and distinguish even disjoint local declarations.
    bool local = block || block_scope();
    if (local && !unnamed && !name.contains("::"))
      full = qualify(".__local." + to_string(ctx.unique++) + "::" + name);
    auto &r = ctx.new_record(full, key.loc);
    t = r.type;
    t->unit_local = ns.contains("__anonymous") || (fn && fn->unit_local()) ||
                    (owner && owner->type->unit_local);
    r.is_union = key.is("union");
    r.is_class = key.is("class");
    r.enclosing = elaborated ? nullptr : owner;
    r.enclosing_function = fn;
    if (r.enclosing && !local) {
      ctx.type_access[full] = {owner, member_access};
      owner->declared_types.try_emplace(full, ++owner->declaration_count);
    }
    if (fn)
      (block ? *block : scopes.back()).names[name] = t;
    else if (elaborated)
      ctx.declarations.bind(ctx.declarations.types, full, key.loc);
    // Canonical paths for local declarations carry a unique block
    // component. They support qualified lookup without leaking a spelling.
    ctx.names[full] = t;
    if (module_scope && linkage_spec && !fn && (!owner || elaborated))
      ctx.modules->global_names.insert(full);
  }
  if (!t->object())
    diagnostic(key.loc, "name is not a class type");
  if (t->record->is_union != key.is("union"))
    diagnostic(key.loc,
               "class key does not match prior declaration of '" + name + "'",
               "E.type.elaborated");
  if (elaborated && via_alias)
    diagnostic(key.loc, "elaborated type cannot name an alias '" + name + "'",
               "E.type.elaborated");
  attach_annotations(values, nullptr, nullptr, t);
  if (spec.intrin_type) {
    if (!class_head)
      diagnostic(key.loc, "intrin_type requires a class declaration",
                 "E.windows.declspec");
    t->record->intrin_type = true;
  }
  if (spec.novtable) {
    if (!class_head || t->record->is_union)
      diagnostic(key.loc, "novtable requires a class or struct declaration",
                 "E.windows.declspec");
    t->record->novtable = true;
  }
  if (!spec.uuid.empty()) {
    if (!class_head)
      diagnostic(key.loc, "expected a class declaration", "E.windows.uuid");
    auto &prior = ctx.type_uuids[t->plain];
    if (!prior.empty() && prior != spec.uuid)
      diagnostic(key.loc, "conflicting class UUIDs", "E.windows.uuid");
    prior = spec.uuid;
  }
  if (class_head) {
    bool defining = !is(";");
    auto r = t->record;
    if (ctx.modules && !module_scope && !fn && !owner && !unnamed)
      ctx.modules->record_class(*r, key, defining);
    if (spec.dll != DllStorage::None) {
      if (t->unit_local ||
          (r->dll != spec.dll && (r->complete || r->dll != DllStorage::None)))
        diagnostic(key.loc, "invalid or conflicting DLL class linkage",
                   "E.windows.dll");
      r->dll = spec.dll;
    }
    r->declared_alignment.merge(aligned ? alignment : -1,
                                r->complete ? r->align : 0, r->complete,
                                defining, key.loc);
    if (defining && ctx.opt.target.abi != Target::MSVC)
      r->align = std::max(r->align, alignment);
  }
  if (define)
    publish(full, t);
  if (take("final"))
    t->record->is_final = true;
  if (define && (is(":") || is("{"))) {
    if (t->record->complete || ctx.pending_member_classes.contains(t))
      diagnostic(key.loc, "redefinition of class '" +
                              (fn ? name : t->record->name) + "'");
    // The defining class-key determines the layout's source location.
    // A forward declaration from an importing unit may have created the
    // canonical type before we replay its owning header.
    t->record->loc = key.loc;
    if (!t->record->primary_template)
      t->record->definition_point = ctx.declarations.epoch;
    t->record->is_class = key.is("class");
    t->record->packing = key.packing;
    t->record->packed_members = bool(spec.attrs.packed);
    // [temp.inst] An implicit instantiation declares its member classes.
    // Even a base class can still be incomplete at this point, as in a
    // cursor derived from the eventual CRTP view.
    auto enclosing = owner;
    while (enclosing && !enclosing->primary_template)
      enclosing = enclosing->enclosing;
    if (enclosing && !fn && !unnamed && (!owner->complete || external_member) &&
        !owner->anonymous_union && !t->record->primary_template &&
        !specialization.empty() &&
        !ctx.instances.at(enclosing->type).explicit_specialization) {
      auto first = pos;
      if (take(":")) {
        while (!done() && !is("{")) {
          if (is("("))
            group("(", ")");
          else if (is("["))
            group("[", "]");
          else
            pop();
        }
      }
      group("{", "}");
      // A deferred member class saves the braced definition alone.
      // Consume a trailing type attribute in the enclosing parser.
      auto packed = gnu_packed(std::span(tokens).subspan(pos));
      DelayedBody body{Tokens(tokens.begin() + first, tokens.begin() + pos),
                       scopes,
                       ns,
                       owner,
                       template_depth,
                       false,
                       packed_class};
      if (packed) {
        t->record->packed_members = true;
        pos += packed;
      }
      // A member template in this class can suspend expansion of the
      // enclosing class pack. Its pattern must stay unexpanded until
      // capture, but following members of the outer class can resume.
      if (packed_class &&
          std::ranges::any_of(body.tokens, [](const Token &token) {
            return token.is("template");
          }))
        expand_packs();
      ctx.pending_member_classes.emplace(
          t, PendingMemberClass{std::move(body), specialization, member_access,
                                alignment});
      return t;
    }
  }
  // The class-head-name can be qualified in an enclosing namespace.
  // Friend declarations, including templates, belong to the innermost
  // namespace of the class even when its definition is written outside it.
  TypeNamespace space{ns};
  if (define && !fn && !owner && name.contains("::") && (is("{") || is(":")))
    space.enter(record_namespace(t->record));
  // An unnamed type in the alias has no implicit anonymous object.
  finish_record(t, key.loc, unnamed && use != SpecifierUse::Alias, define,
                alignment);
  if (definitions && define && !unnamed && !fn && !owner &&
      t->record->complete) {
    auto source = std::span(tokens).subspan(first_token, pos - first_token);
    definitions->add(ctx, *t->record, key.loc, source,
                     !module_prefix().empty());
  }
  return t;
}

void Parser::ClassBodies::finish(Parser &parser) {
  active = parent;
  for (auto f : bodies) {
    if (parent)
      parent->push_back(f);
    else
      parser.schedule_member(f, f->loc);
  }
}

void Parser::finish_record(Ty t, const Loc &loc, bool unnamed, bool define,
                           int alignment) {
  ClassBodies pending{{}, ctx.pending_bodies};
  if (take(":"))
    base_clause(t->record);
  if (is("{") && define) {
    // [class.union.anon] A following declarator makes an ordinary object
    // of an unnamed type. Windows also allows a data-only nameless struct
    // as a member. Keep the subobject's own layout and packing.
    auto &r = *t->record;
    bool structure =
        owner && !r.is_class && !r.is_union && ctx.opt.target.windows_x64();
    // The attribute may follow the closing brace. Find it before placing
    // the first field, without changing packing in nested definitions.
    size_t trailing = 0;
    for (size_t i = pos, depth = 0; i < tokens.size(); ++i) {
      if (tokens[i].is("{"))
        ++depth;
      else if (tokens[i].is("}") && --depth == 0) {
        auto rest = std::span(tokens).subspan(i + 1);
        trailing = gnu_packed(rest);
        if (trailing)
          r.packed_members = true;
        if (unnamed && (r.is_union || structure) && trailing < rest.size() &&
            rest[trailing].is(";")) {
          r.anonymous_union = r.is_union;
          r.anonymous_struct = structure;
        }
        break;
      }
    }
    // Windows also permits an unnamed struct or union type with its own
    // declarator here. Its fields belong to the declared subobject.
    bool windows_member = unnamed && ctx.opt.target.windows_x64() &&
                          (structure || (r.is_union && !r.anonymous_union));
    if (owner && owner->anonymous_union && !windows_member)
      diagnostic(loc, "nested type in an anonymous union", "E.union.anonymous");
    record_body(t->record);
    pos += trailing;
    if (alignment && t->record->align > alignment)
      diagnostic(loc, "alignas weakens natural alignment");
  }
  pending.finish(*this);
}

void Parser::conversion_declaration(Spec spec, size_t start) {
  auto loc = need("operator").loc;
  Spec out;
  Ty result = pointer_ops(specifiers(out));
  need("(");
  Declarator d{result, "operator " + result->name, loc};
  if (owner->complete && !instantiating_function)
    d.name = owner->name + "::" + d.name;
  d.params = parameters(d.variadic);
  if (d.variadic ||
      (!d.params.empty() &&
       (d.params.size() != 1 || !d.params.front()->object_parameter)))
    diagnostic(loc, "a conversion function cannot have non-object parameters",
               "E.conversion.declaration");
  if (spec.is_static)
    diagnostic(loc, "a conversion function cannot be static",
               "E.conversion.declaration");
  if (abbreviated_declaration(d, spec, start))
    return;
  function(d, spec);
}
Spec Parser::member_specifiers() {
  Spec spec;
  while (is("constexpr") || is("explicit") || is("inline") || is("consteval") ||
         is("virtual") || special_member_declspec()) {
    if (special_member_declspec())
      windows_declspec(spec);
    else if (take("constexpr"))
      spec.constant = true;
    else if (take("consteval"))
      spec.immediate = true;
    else if (take("virtual"))
      spec.is_virtual = true;
    else if (take("explicit")) {
      spec.explicit_ctor = true;
      if (take("(")) {
        spec.explicit_ctor = constant_condition(expression());
        need(")");
      }
    } else if (take("inline"))
      spec.inline_decl = true;
  }
  return spec;
}
// [namespace.udecl] Merge functions from each using-declaration. A
// corresponding declaration in the derived class hides the base method.
// Functions from distinct bases are still distinct overload candidates.
void Parser::merge_members(Record &r) {
  for (auto &[id, imports] : r.imports) {
    auto dest = r.name + "::" + id;
    for (auto &entry : imports) {
      auto source = entry.declaring->name + "::" + id;
      if (auto found = ctx.overloads.find(source);
          found != ctx.overloads.end() || id == "operator=") {
        Overloads members;
        if (found != ctx.overloads.end())
          members = found->second;
        if (id == "operator=")
          ctx.include_assignments(entry.declaring, members);
        auto &set = ctx.overloads[dest];
        for (auto method : members) {
          auto hides = [&](Function *decl) {
            if (method == decl)
              return true;
            return decl->owner == &r && method->is_const == decl->is_const &&
                   method->is_volatile == decl->is_volatile &&
                   method->variadic == decl->variadic &&
                   method->ref_qualifier == decl->ref_qualifier &&
                   std::ranges::equal(method->params, decl->params,
                                      [](auto a, auto b) {
                                        return a->type->plain == b->type->plain;
                                      });
          };
          if (std::ranges::none_of(set, hides))
            set.push_back(method);
        }
      }
      if (auto found = ctx.generic.find(source); found != ctx.generic.end()) {
        auto &members = found->second;
        auto &set = ctx.generic[dest];
        for (auto def : members)
          if (std::ranges::find(set, def) == set.end())
            set.push_back(def);
      }
    }
  }
}

void Parser::complete_layout(Record &record) {
  // Abstractness determines which virtual bases are potentially
  // constructed subobjects of this class ([class.base.init]).
  record.layout_dispatch(ctx.opt.target);
  // An override can be virtual without spelling the specifier. Microsoft
  // decoration includes virtualness, so carry the declaration's DLL
  // linkage from its provisional spelling to the final one.
  if (ctx.opt.target.abi == Target::MSVC)
    for (auto f : record.methods) {
      if (!f->is_virtual || !f->symbol.starts_with('?'))
        continue;
      auto symbol = ctx.mangle(*f);
      if (symbol == f->symbol)
        continue;
      auto dll = DllStorage::None;
      if (ctx.dll_imports.erase(f->symbol))
        dll = DllStorage::Import;
      else if (ctx.dll_exports.erase(f->symbol))
        dll = DllStorage::Export;
      f->symbol = std::move(symbol);
      ctx.dll_linkage(f->symbol, dll, f->loc,
                      f->defined && !(f->inline_decl && f->weak), f->local);
    }
  finish_layout(record, ctx.opt.target);
}

void Parser::check_mutable(Ty type, const Loc &loc, bool function) const {
  while (type->array())
    type = type->elem;
  if (function || type->ref() || type->is_const)
    diagnostic(loc, "mutable requires a non-const non-reference data member",
               "E.decl.mutable");
}

// Microsoft C4200: a trailing array with unknown bound contributes
// element alignment and no payload. Keep its type incomplete so sizeof
// on the array itself remains ill-formed.
bool Parser::flexible_member(Ty type) const {
  return ctx.opt.ms_extensions && ctx.opt.target.windows_x64() &&
         type->array() && !type->count && !type->elem->incomplete() &&
         !needs_destruction(type->elem);
}

// A source declarator and a substituted field use the same checks,
// placement and declaration order.
void Parser::add_field(Record &record, Variable &v) {
  auto &name = v.name;
  // Union alternatives share the same offset and can each be unbounded.
  if (!record.is_union && !record.fields.empty()) {
    auto prior = record.fields.back()->type;
    if (prior->array() && !prior->count)
      diagnostic(v.loc, "a flexible array member must be last",
                 "E.windows.flexible");
  }
  if (record.field(name) &&
      !(name == "_" && ctx.opt.dialect.year >= 26 && !record.anonymous_union &&
        !record.anonymous_holder(name)))
    diagnostic(v.loc, "duplicate member '" + name + "'",
               record.anonymous_holder(name) ? "E.union.conflict" : "E.sema");
  if (record.is_union && v.type->ref())
    diagnostic(v.loc, "union member cannot have reference type",
               "E.union.reference");
  if (record.is_union && v.has_initializer() &&
      std::ranges::any_of(record.fields, &Variable::has_initializer))
    diagnostic(v.loc, "only one union member may have a default initializer",
               "E.union.initializer");
  check_exposure(v.loc, v.type, false, &record);
  if (v.anonymous_struct ||
      (v.anonymous_union && v.type->record->has_anonymous_struct))
    record.has_anonymous_struct = true;
  v.alignment = std::max(field_alignment(v.type, v.packing), v.alignment);
  place_field(record, v, ctx.opt.target);
  if (name.empty())
    record.padding.emplace_back(record.fields.size(), &v);
  else
    record.fields.push_back(&v);
}

void Parser::record_body(Record *r) {
  auto previous = owner;
  auto previous_access = member_access;
  member_access = r->is_class ? Access::Private : Access::Public;
  auto pending_start = deferred.size();
  auto defaults_start = class_defaults.size();
  auto contracts_start = class_contracts.size();
  owner = r;
  need("{");
  if (r->primary_template && !r->bases.empty() && !scopes.empty())
    scopes.back().parameter_owner = r;
  push();
  scopes.back().class_scope = r;
  // The injected class name is visible in nested template arguments and
  // constraints, including the independent parser used for substitution.
  auto injected = unqualified(r->name);
  scopes.back().names[injected.substr(0, injected.find('<'))] = r->type;
  while (!take("}")) {
    DeclarationAttributes prefix;
    attributes(&prefix);
    if (is(";") || is("private") || is("protected") || is("public") ||
        is("static_assert") || is("using") || is("template") ||
        (is("consteval") && is("{", 1)))
      prefix.check();
    if (is("consteval") && is("{", 1)) {
      immediate_block();
      continue;
    }
    if (take(";"))
      continue;
    if (is("private") || is("protected") || is("public")) {
      auto label = pop();
      member_access = label.is("public")      ? Access::Public
                      : label.is("protected") ? Access::Protected
                                              : Access::Private;
      need(":");
      continue;
    }
    if (is("static_assert")) {
      parse_static_assert();
      continue;
    }
    if (r->anonymous_struct &&
        (is("friend") || is("using") || is("template") || is("typedef") ||
         is("operator") || is("static")))
      diagnostic(peek().loc,
                 "expected a non-static field in an anonymous struct",
                 "E.windows.anonymous");
    if (r->anonymous_union && (is("friend") || is("using") || is("template") ||
                               is("typedef") || is("operator") || is("static")))
      diagnostic(
          peek().loc,
          "an anonymous union can only declare public non-static data members",
          "E.union.anonymous");
    if (is("using")) {
      using_decl();
      continue;
    }
    if (is("template")) {
      template_decl();
      if (packed_class)
        expand_packs();
      continue;
    }
    auto saved = pos;
    auto spec = member_specifiers();
    spec.attrs = prefix;
    if (is("friend")) {
      auto saved_friend = friend_class;
      friend_class = r;
      owner = nullptr;
      spec.friend_decl = true;
      auto keyword = pos++;
      if (!qualified_special_member(std::move(spec), saved)) {
        // A qualified type in an ordinary friend declaration can share
        // the same prefix. Replay it in the declaring class's scope.
        pos = keyword;
        owner = r;
        friend_class = saved_friend;
        if (saved == pos && friend_type(*r)) {
          prefix.check();
          continue;
        }
        pos = saved;
        friend_class = r;
        owner = nullptr;
        declaration(true, false, false, std::move(prefix));
      }
      owner = r;
      friend_class = saved_friend;
      continue;
    }
    bool destructor = take("~");
    auto name = unqualified(r->name);
    auto simple = name.substr(0, name.find('<'));
    if ((is(simple) || is(name)) && is("(", 1)) {
      auto loc = pop().loc;
      need("(");
      Declarator d{ty[K::Void], destructor ? "~" + name : name, loc};
      d.params = parameters(d.variadic);
      if (destructor || !abbreviated_declaration(d, spec, saved))
        function(d, spec, !destructor, destructor);
    } else if (is("operator") && (peek(1).id() || is("::", 1) || is("[:", 1))) {
      conversion_declaration(spec, saved);
    } else {
      pos = saved;
      declaration(true, true, false, std::move(prefix));
    }
  }
  r->end_packing = tokens[pos - 1].packing;
  merge_members(*r);
  complete_layout(*r);
  observe_layout(ctx, *r, "definition");
  // Complete the class layer of each saved lookup environment. Keep the
  // parameter scope and any intervening nested classes above this layer.
  for (size_t i = defaults_start; i < class_defaults.size(); ++i) {
    auto v = class_defaults[i];
    if (!v->pending_default)
      continue;
    auto &saved = ctx.default_initializers.at(v);
    if (saved.scopes.empty())
      saved.scopes = scopes;
    else
      saved.scopes.at(scopes.size() - 1) = scopes.back();
  }
  for (size_t i = contracts_start; i < class_contracts.size(); ++i) {
    auto &saved = class_contracts[i]->contracts->scope;
    saved.scopes.at(scopes.size() - 1) = scopes.back();
  }
  // Install all signatures and definition contexts before parsing any
  // body. A class specialization does not instantiate every member.
  for (size_t i = pending_start; i < deferred.size(); ++i) {
    auto &[func, body] = deferred[i];
    if (func->is_deleted || func->body || ctx.delayed.contains(func))
      continue;
    ctx.delayed.emplace(
        func, DelayedBody{std::move(body), scopes, ns, owner, template_depth});
  }
  complete_special_members(*r);
  for (auto method : r->methods) {
    if (!method->defaulted || !transfer_member(*method))
      continue;
    auto plan = declared_transfer(*method);
    method->is_deleted = plan.deleted;
    if (!method->explicit_noexcept)
      method->no_throw = plan.no_throw;
    if (plan.deleted)
      method->body = nullptr;
  }
  for (auto method : r->methods)
    if (method->body_requested() && method->defaulted &&
        transfer_member(*method))
      require_body(method, method->loc);
  // Both defaults can depend on the layout of an enclosing class.
  // Check ordinary declarations even if no caller uses the default.
  if (!previous || previous->complete) {
    if (specialization.empty()) {
      for (size_t i = contracts_start; i < class_contracts.size(); ++i)
        check_contracts(*class_contracts[i]);
      for (size_t i = defaults_start; i < class_defaults.size(); ++i) {
        auto v = class_defaults[i];
        if (v->storage == Storage::Parameter)
          parameter_default(v, v->loc);
        else
          member_default(v);
      }
    }
    class_defaults.resize(defaults_start);
    class_contracts.resize(contracts_start);
  }
  define_comparisons(*r);
  select_virtual_deallocation(*r);
  // [class.mem.general] A nested class member function body is also a
  // complete-class context of the enclosing class. Keep the inner lookup
  // environment above, then parse bodies after the outer layout is known.
  if (!previous || previous->complete) {
    for (size_t i = pending_start; i < deferred.size(); ++i) {
      auto f = deferred[i].first;
      // [temp.inst] Completing a specialization does not require bodies of
      // nonvirtual members, including destructors. Virtual dispatch still
      // needs definitions when its table is emitted.
      auto saved = ctx.delayed.find(f);
      bool library_body = saved != ctx.delayed.end() &&
                          !saved->second.tokens.empty() &&
                          saved->second.tokens.front().library_body;
      if (f->instantiated && f->is_virtual)
        ctx.pending_bodies->push_back(f);
      // [dcl.fct.def.default] Defaulting a constructor on its first
      // declaration does not define it yet. Building its prelude can
      // instantiate subobject constructors and cleanup destructors.
      else if ((!f->instantiated && !library_body &&
                !(f->ctor && f->defaulted_first())) ||
               f->is_virtual || f->body_requested())
        require_body(f, f->loc);
    }
    deferred.resize(pending_start);
  }
  if (r->dll == DllStorage::Export && ctx.opt.target.abi == Target::MSVC)
    export_special_members(*r);
  leave();
  owner = previous;
  member_access = previous_access;
}
namespace {
bool fits_enumerator(Ty type, uint64_t n, bool negative) {
  auto kind = type->ir_type();
  return ir::normalize(n, kind) == n &&
         (ir::sign(kind) && int64_t(n) < 0) == negative;
}
} // namespace
Ty Parser::enumeration(SpecifierUse use) {
  auto first_token = pos;
  auto loc = need("enum").loc;
  bool scoped = take("class") || take("struct");
  attributes();
  Spec attributes_spec;
  while (is("__declspec") && ctx.opt.target.windows_x64()) {
    auto where = peek().loc;
    windows_declspec(attributes_spec, true);
    if (attributes_spec.aligned || attributes_spec.dll != DllStorage::None)
      diagnostic(where, "unsupported enumeration attribute",
                 "E.windows.declspec");
  }
  auto values = std::exchange(annotations, {});
  bool named = peek().id() || is("::");
  if (scoped && !named)
    diagnostic(loc, "scoped enumeration requires a name", "E.enum.name");
  string id =
      named ? qualified_id() : "__anonymous_enum_" + to_string(ctx.unique++);
  bool qualified = id.contains("::");
  string full = qualify(id);
  Ty base = ty[K::Int];
  bool explicit_base = take(":");
  if (explicit_base) {
    Spec spec;
    base = specifiers(spec)->plain;
    if (!base->integral())
      diagnostic(loc, "underlying enum type must be integral", "E.enum.base");
  }
  bool fixed = scoped || explicit_base;
  bool define = use == SpecifierUse::Declaration ||
                (use == SpecifierUse::Alias && is("{"));
  bool body = define && is("{");
  bool opaque = define && is(";");
  if (opaque && !fixed)
    diagnostic(loc, "opaque enumeration needs a fixed underlying type",
               "E.enum.base");
  if (!body && !opaque && fixed)
    diagnostic(loc,
               "an elaborated enum type cannot specify a scope key or base",
               "E.type.elaborated");
  if (owner && owner->anonymous_union && (body || opaque))
    diagnostic(loc, "nested enum declaration in an anonymous union",
               "E.union.anonymous");
  bool local = block_scope();
  bool via_alias = false;
  // [dcl.enum] An unqualified enum-head introduces its name in the
  // current scope, even for an opaque declaration. Inherited or outer
  // types only participate in an elaborated type reference.
  Ty t = nullptr;
  if (!qualified && (body || opaque) && !(ctx.modules && !fn && !owner)) {
    auto &names = local ? scopes.back().names.view() : ctx.names;
    if (auto it = names.find(local ? id : full); it != names.end())
      t = it->second;
  } else
    t = lookup_type(id, false, &loc, LookupKind::TypeOnly, &via_alias);
  if (qualified && !t)
    diagnostic(loc, "unknown enumeration '" + id + "'", "E.lookup.type");
  if (qualified && opaque)
    diagnostic(loc, "qualified opaque enumeration declaration", "E.enum.name");
  if (module_scope && (body || opaque))
    check_header_tag(full, loc);
  bool same_scope = t && t->name == full;
  if (ctx.modules && t && (body || opaque) && !fn && !owner)
    same_scope =
        same_module_entity(full, t->name, ctx.global_attachment(t), loc);
  if (qualified && body &&
      (owner || fn || !same_scope || !encloses_namespace(scope_of(full))))
    diagnostic(loc,
               "enumeration definition does not match an enclosing declaration",
               "E.enum.name");
  if (t && (body || opaque) && !local && !same_scope)
    t = nullptr;
  if (t && owner && !local && !qualified && (body || opaque)) {
    auto prior = ctx.type_access.find(full);
    if (prior != ctx.type_access.end() && prior->second.second != member_access)
      diagnostic(loc, "enumeration redeclared with different access",
                 "E.member.access");
  }
  if (t && via_alias)
    diagnostic(loc, "elaborated type cannot name an alias '" + id + "'",
               "E.type.elaborated");
  if (t && !body && !opaque)
    require_type_access(id, loc);
  if (!t) {
    if (!body && !opaque)
      diagnostic(loc, "unknown enumeration '" + id + "'", "E.lookup.type");
    if (local)
      full += ".__local." + to_string(ctx.unique++);
    if (full == "std::align_val_t")
      t = allocation_alignment(ty);
    else {
      t = ty.add({K::Enum, full, base->size(), base->align()});
      t->elem = base;
      t->unit_local = ns.contains("__anonymous") || (fn && fn->unit_local()) ||
                      (owner && owner->type->unit_local);
      t->scoped = scoped;
      t->fixed_base = fixed;
    }
    if (module_scope && linkage_spec && !fn && !owner)
      ctx.modules->global_names.insert(full);
    alias(id, t, loc);
  } else if (ctx.modules && !module_scope && !fn && !owner &&
             (body || opaque)) {
    // An opaque declaration and a definition can arrive from different
    // headers. Both make the same enumeration name visible in their unit.
    publish(full, t);
  }
  if (t->k != K::Enum)
    diagnostic(loc, "name is not an enumeration");
  if (!attributes_spec.uuid.empty()) {
    if (!define || (!body && !is(";")))
      diagnostic(loc, "expected an enum declaration", "E.windows.uuid");
    auto &prior = ctx.type_uuids[t->plain];
    if (!prior.empty() && prior != attributes_spec.uuid)
      diagnostic(loc, "conflicting enum UUIDs", "E.windows.uuid");
    prior = attributes_spec.uuid;
  }
  if (ctx.opt.dialect.year >= 26)
    reflections(ctx).enum_locations.try_emplace(t, loc, fn);
  attach_annotations(values, nullptr, nullptr, t);
  if ((body || scoped || explicit_base) &&
      (scoped != t->scoped || fixed != t->fixed_base ||
       (fixed && base != t->elem)))
    diagnostic(loc, "inconsistent enumeration redeclaration", "E.enum.base");
  if (!body)
    return t;
  if (ctx.enumerators.contains(t))
    diagnostic(loc, "enumeration is already defined", "E.decl.redefinition");
  // [dcl.enum] A qualified definition inhabits the target scope of
  // the prior opaque declaration. Enter it for the enumerator list,
  // including lookup in initializers and unscoped member injection.
  struct RestoreEnumScope {
    Parser &p;
    Record *owner;
    Access access;
    ~RestoreEnumScope() {
      p.owner = owner;
      p.member_access = access;
    }
  } restore{*this, owner, member_access};
  TypeNamespace space{ns};
  if (qualified) {
    auto target = scope_of(t->name);
    if (auto it = ctx.type_access.find(t->name); it != ctx.type_access.end()) {
      owner = it->second.first;
      member_access = it->second.second;
      target = record_namespace(owner);
    }
    space.enter(std::move(target));
  }
  auto &members = ctx.enumerators[t];
  need("{");
  // Before the closing brace a fixed enumeration's enumerators have the
  // underlying type. Their names are visible even in a scoped enumeration.
  push();
  uint64_t previous = 0, largest = 0;
  int64_t smallest = 0;
  Ty pending = base;
  std::unordered_map<Variable *, Args> enumerator_annotations;
  while (!take("}")) {
    auto item = identifier();
    attributes();
    uint64_t bits = 0;
    bool negative = false;
    if (take("=")) {
      auto init = expression(2);
      Ty type = init->type;
      if (!type || !(type->integral() || (type->k == K::Enum && !type->scoped)))
        diagnostic(item.loc, "expected an integral constant expression",
                   "E.enum.init");
      bits = constant(ctx, init);
      negative = ir::sign(type->ir_type()) && int64_t(bits) < 0;
      if (!fixed)
        pending = type->k == K::Enum ? type->elem : type->plain;
    } else if (!members.empty()) {
      bool prev_negative =
          ir::sign(pending->ir_type()) && int64_t(previous) < 0;
      if (!prev_negative && previous == UINT64_MAX)
        diagnostic(item.loc, "no integer type represents the next enumerator",
                   "E.enum.range");
      bits = previous + 1;
      negative = prev_negative && bits != 0;
    }
    if (!fits_enumerator(pending, bits, negative)) {
      if (fixed)
        diagnostic(item.loc, "enumerator outside underlying type range",
                   "E.enum.range");
      for (auto k : {K::Int, K::UInt, K::Long, K::ULong, K::LLong, K::ULLong}) {
        if (fits_enumerator(ty[k], bits, negative)) {
          pending = ty[k];
          break;
        }
      }
    }
    if (negative)
      smallest = std::min(smallest, int64_t(bits));
    else
      largest = std::max(largest, bits);
    previous = bits;
    auto v = ctx.variable(item.text, pending, item.loc, Storage::Enumerator);
    if (!annotations.empty())
      enumerator_annotations[v] = std::exchange(annotations, {});
    v->constant = true;
    v->folded = ctx.literal(item.loc, pending, bits);
    if (!ctx.globals.emplace(t->name + "::" + item.text, v).second)
      diagnostic(item.loc, "duplicate enumerator", "E.decl.redefinition");
    // [basic.scope.pdecl, dcl.enum] Each unscoped enumerator also
    // inhabits the enclosing scope as soon as its definition ends.
    // Both qualified names must designate the same variable, including
    // its provisional type until the closing brace.
    if (!scoped && !local && !ctx.globals.emplace(qualify(item.text), v).second)
      diagnostic(item.loc, "redefinition of '" + item.text + "'",
                 "E.decl.redefinition");
    if (!scoped && !local && owner)
      ctx.declarations.member_enumerators.emplace(
          qualify(item.text), std::pair{owner, member_access});
    declare(v);
    members.push_back(v);
    if (take("}"))
      break;
    need(",");
  }
  leave();
  if (!fixed) {
    base = nullptr;
    for (auto k : {K::Int, K::UInt, K::Long, K::ULong, K::LLong, K::ULLong})
      if (fits_enumerator(ty[k], largest, false) &&
          fits_enumerator(ty[k], uint64_t(smallest), smallest < 0)) {
        base = ty[k];
        break;
      }
    if (!base)
      diagnostic(loc, "no integer type represents all enumerators",
                 "E.enum.range");
    t->elem = base;
    t->bytes = base->size();
    t->alignment = base->align();
  }
  for (auto v : members) {
    v->type = t;
    v->folded = ctx.literal(v->loc, t, v->folded->bits);
    if (auto it = enumerator_annotations.find(v);
        it != enumerator_annotations.end())
      attach_annotations(it->second, v);
    if (!scoped) {
      if (local)
        declare(v);
      publish(qualify(v->name), nullptr, v);
    }
  }
  if (definitions && named && !owner && !fn)
    definitions->add_enum(
        ctx, t, members, loc,
        std::span(tokens).subspan(first_token, pos - first_token),
        !module_prefix().empty());
  return t;
}
} // namespace cf::front
