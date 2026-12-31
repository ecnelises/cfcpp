#include "front/diagnostic.hpp"
#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Identify the class pattern named by the out-of-class definition. The
// declarator may use fresh parameter names, including in partial
// specializations.
bool match_class_head(const Parser &parser, const Template &record,
                      const Template &head, vector<Tokens> args) {
  if (!record.record || !equivalent_heads(record, head, &parser) ||
      (record.partial ? record.pattern.size() : record.params.size()) !=
          args.size())
    return false;
  Map<string> names;
  for (size_t i = 0; i < head.params.size(); ++i) {
    auto &a = record.params[i];
    auto &b = head.params[i];
    names.emplace(b.name, a.name);
  }
  for (size_t i = 0; i < args.size(); ++i) {
    auto &arg = args[i];
    rename_parameters(arg, names);
    if (record.partial) {
      if (!std::ranges::equal(arg, record.pattern[i], {}, &Token::text,
                              &Token::text))
        return false;
    } else {
      auto &p = record.params[i];
      if (arg.size() != (p.pack ? 2u : 1u) || !arg.front().is(p.name) ||
          (p.pack && !arg.back().is("...")))
        return false;
    }
  }
  return true;
}
} // namespace

bool Parser::member_definition(const Template &head, size_t prefix,
                               bool abbreviated_member, size_t body_start) {
  auto &body = head.body;
  auto id = unqualified(head.name);
  size_t member = 0;
  // A qualified type in a return type or parameter is not the declarator.
  for (size_t i = 1; i + 1 < body.size(); ++i) {
    if (body[i].is("{") || body[i].is("="))
      break;
    if (!body[i].is(id))
      continue;
    if (head.record && !(body[i + 1].is("{") || body[i + 1].is(":") ||
                         body[i + 1].is("final")))
      continue;
    if (!head.record && !head.variable && head.conversion_type.empty() &&
        !body[i + 1].is("("))
      continue;
    if (head.variable &&
        !((head.partial && body[i + 1].is("<")) || body[i + 1].is("=") ||
          body[i + 1].is(";") || body[i + 1].is("[") || body[i + 1].is("{") ||
          body[i + 1].is("(")))
      continue;
    size_t first = i - size_t(body[i - 1].is("~"));
    if (first >= 2 && body[first - 1].is("::")) {
      member = first;
      break;
    }
  }
  if (!member)
    return false;
  size_t last = member - 1;
  // A nested ordinary class belongs to the enclosing specialization.
  // Keep its suffix until that specialization has been completed.
  auto nested = last;
  while (nested >= 3 && body[nested - 1].id() && body[nested - 2].is("::") &&
         !keyword(body[nested - 1].text))
    nested -= 2;
  if (nested && (body[nested - 1].is(">") || body[nested - 1].is(">>")))
    last = nested;
  size_t start = last - 1;
  bool dependent = body[start].is(">") || body[start].is(">>");
  if (dependent) {
    int depth = 0;
    for (;;) {
      auto &t = body[start];
      if (t.is(">"))
        ++depth;
      if (t.is(">>"))
        depth += 2;
      if (t.is("<") && --depth == 0)
        break;
      if (!start)
        return false;
      --start;
    }
    if (!start)
      return false;
    --start;
  }
  if (!body[start].id())
    return false;
  size_t base = start;
  while (start >= 2 && body[start - 1].is("::") && body[start - 2].id() &&
         !keyword(body[start - 2].text))
    start -= 2;
  // Resolve each qualifier before looking up the next component. For
  // instance, a using-directive can make Outer visible without placing
  // Outer::Inner in the current namespace. Preserve the token range for
  // redeclaration matching, including an initial global qualifier.
  bool global = start && body[start - 1].is("::");
  string name = global ? "::" : "";
  for (auto i = start; i <= base; ++i) {
    if (body[i].is("::"))
      resolve_qualifier(name, body[i - 1].loc);
    name += body[i].text;
  }
  if (global)
    --start;
  auto in_scope = [&](const string &scope) {
    if (!ns.empty() && ns != scope && !scope.starts_with(ns + "::"))
      diagnostic(head.loc, "member definition outside an enclosing namespace",
                 "E.template.scope");
  };
  // The only template-head of X<int>::f may belong to f. A concrete
  // qualifier denotes an already specialized class in that case.
  Ty exact = nullptr;
  if (dependent && !body.front().is("template") &&
      std::ranges::none_of(head.params, [&](const auto &param) {
        auto args = std::span(body).subspan(base + 1, last - base - 1);
        return std::ranges::find(args, param.name, &Token::text) != args.end();
      })) {
    Parser qualifier(ctx, Tokens(body.begin() + base + 1, body.begin() + last));
    qualifier.scopes = scopes;
    qualifier.ns = ns;
    auto type = qualifier.template_type(name, body[base].loc, true);
    auto specialization = ctx.instances.find(type);
    if (specialization != ctx.instances.end() &&
        specialization->second.explicit_class) {
      if (!type->record->complete)
        diagnostic(head.loc,
                   "member definition of an incomplete specialization",
                   "E.member.definition");
      exact = type;
    }
  }
  if (!dependent || exact) {
    // A member template of a non-template class uses its only template
    // head for the member. Retain that head for ordinary redeclaration
    // matching in the member's own scope.
    auto type =
        exact ? exact
              : lookup_type(name, false, &body[base].loc, LookupKind::TypeOnly);
    auto space = type ? std::optional<string>{} : namespace_target(name);
    if (!space && (!type || !type->object()))
      diagnostic(body[start].loc,
                 "expected a class or namespace name '" + name + "'",
                 "E.lookup.name");
    in_scope(space ? *space : scope_of(type->plain->name));
    Tokens full;
    if (tokens[prefix].is("template")) {
      auto saved = pos;
      pos = prefix;
      need("template");
      template_args();
      if (is("requires"))
        requires_clause();
      full.assign(tokens.begin() + prefix, tokens.begin() + pos);
      pos = saved;
    }
    if (space) {
      // [namespace.def] Match an existing namespace member in that
      // namespace, retaining the original parameter list and definition.
      full.insert(full.end(), body.begin(), body.begin() + start);
      full.insert(full.end(), body.begin() + member, body.end());
      Parser p(ctx, std::move(full));
      p.ns = *space;
      p.external_member = true;
      p.template_decl();
      return true;
    }
    size_t offset = full.size();
    full.insert(full.end(), body.begin(), body.end());
    define_member({std::move(full), offset + start, offset + member, true,
                   false, (member - 1 - last) / 2},
                  type->plain, {});
    return true;
  }

  Parser parser(ctx, Tokens(body.begin() + base + 1, body.begin() + last));
  auto args = parser.template_args();
  // A using-declaration names the primary. Its local lookup entry
  // need not contain partial specializations declared subsequently.
  // Match the outer head against the primary's full declaration set.
  for (auto primary : type_templates(name, head.loc, LookupKind::TypeOnly)) {
    if (!primary->record)
      continue;
    auto it = ctx.generic.find(primary->name);
    if (it == ctx.generic.end())
      continue;
    for (auto record : it->second) {
      if (!match_class_head(*this, *record, head, args))
        continue;
      in_scope(record->scope);
      if (body.front().is("template")) {
        Template inner;
        size_t consumed = 0;
        parse_template_head(ctx, head, body, inner, consumed);
      }
      auto &members = ctx.class_members[record];
      // A nested class may itself have been defined out of line. Look
      // for the member in the innermost available definition along the
      // written class path, before binding the specialization.
      auto suffix = std::span(body).subspan(last, member - last + 1);
      std::span<const Token> declarations = record->body;
      size_t matched = 0;
      if (head.record || member > last + 1)
        for (auto &prior : members.definitions) {
          if (!prior.head || !prior.head->record)
            continue;
          auto begin = prior.member - 2 * prior.nested - 1;
          auto path =
              std::span(prior.tokens).subspan(begin, prior.member - begin + 1);
          if (path.size() > suffix.size() || path.size() <= matched ||
              !std::ranges::equal(path, suffix.first(path.size()), {},
                                  &Token::text, &Token::text))
            continue;
          if (path.size() == suffix.size()) {
            if (head.record)
              diagnostic(body[member].loc,
                         "redefinition of member class '" + id + "'",
                         "E.template.redecl");
            continue;
          }
          declarations = std::span(prior.tokens).subspan(prior.member + 1);
          matched = path.size();
        }
      if (!id.starts_with("operator") &&
          std::ranges::none_of(declarations,
                               [&](const Token &t) { return t.is(id); }))
        diagnostic(body[member].loc,
                   "no member named '" + id + "' in '" + record->name + "'",
                   "E.member.definition");
      if (!head.record && !head.variable && member == last + 1 && body_start)
        check_external_member_calls(*record, head, member, body_start);
      // An abbreviated member has its own template parameters even
      // when the only written template-head belongs to the class.
      auto &def = members.definitions.emplace_back(MemberDefinition{
          body, start, member,
          body.front().is("template") || abbreviated_member, head.variable,
          (member - 1 - last) / 2, record, &head});
      // A specialization may already exist when its definition is read.
      // New specializations see this definition via register_class_members.
      auto count = members.specializations.size();
      for (size_t i = 0; i < count; ++i) {
        auto &[type, binding] = members.specializations[i];
        define_member(def, type, binding);
      }
      return true;
    }
  }
  if (!head.params.empty())
    diagnostic(head.loc, "template head does not match the enclosing class",
               "E.template.member");
  return false;
}

void Parser::register_class_members(const Template &def, Ty type) {
  auto &members = ctx.class_members[&def];
  auto &entry = members.specializations.emplace_back(type, scopes.back());
  for (auto &item : members.definitions)
    define_member(item, type, entry.second);
}
void Parser::define_member(const MemberDefinition &def, Ty type,
                           Scope binding) {
  auto outer = type;
  if (!outer->record->bases.empty())
    binding.parameter_owner = outer->record;
  Scope current;
  for (auto i = def.member - 2 * def.nested; i < def.member; i += 2) {
    auto label = unqualified(type->name);
    current.names[label.substr(0, label.find('<'))] = type;
    auto &part = def.tokens[i];
    auto nested = ctx.names.find(type->name + "::" + part.text);
    if (nested == ctx.names.end() || !nested->second->object())
      diagnostic(part.loc,
                 "no nested class named '" + part.text + "' in '" + type->name +
                     "'",
                 "E.member.definition");
    type = nested->second->plain;
    // The enclosing class can acquire out-of-class definitions before
    // this nested type is needed. The class template owns their tokens.
    auto pending = ctx.pending_member_classes.find(type);
    if (pending != ctx.pending_member_classes.end()) {
      pending->second.members.push_back({&def, outer, std::move(binding)});
      return;
    }
  }
  if (def.head) {
    // Match the declarator by position but keep the definition's written
    // names. Rewriting a token can turn a reference to a base member
    // into a template parameter or change an unrelated name. A deferred
    // nested member reaches this point only once its owner is complete.
    rebind_parameters(binding, def.primary->params, def.head->params);
    binding.parameter_head = def.head;
    for (const auto &param : def.head->params) {
      if (!param.template_params)
        continue;
      // [temp.param] A template template parameter uses the nested
      // defaults from this definition.
      auto local = std::make_shared<TemplateParam>(param);
      if (param.pack) {
        for (auto &id : binding.packs.at(param.name).names)
          binding.template_heads[id] = local;
      } else
        binding.template_heads[param.name] = local;
    }
  }
  auto label = unqualified(type->name);
  auto name = label.substr(0, label.find('<'));
  current.names[name] = current.names[label] = type;
  auto source = def.tokens;
  // A second template-head must be replayed as a member template. Only
  // ordinary nested classes are completed by the record parser here.
  bool member_class = !def.templated && def.head && def.head->record;
  if (def.templated || member_class) {
    source.erase(source.begin() + def.qualifier, source.begin() + def.member);
  } else {
    auto target = def.member + size_t(source[def.member].is("~"));
    if (source[target].is(name) && target + 1 < source.size() &&
        source[target + 1].is("("))
      source[target].text = label;
    source[def.qualifier].text = label;
    source.erase(source.begin() + def.qualifier + 1,
                 source.begin() + def.member - 1);
  }
  // [temp.inst] Merely completing a class specialization does not
  // instantiate its static data member definitions. Keep the declaration
  // available to unevaluated operands and to members defined earlier.
  if (def.variable && !def.templated) {
    auto &id = def.tokens[def.member];
    auto qualified = type->name + "::" + id.text;
    auto it = ctx.globals.find(qualified);
    if (it == ctx.globals.end() || it->second->owner != type->record)
      diagnostic(id.loc,
                 "no static data member named '" + id.text + "' in '" +
                     type->name + "'",
                 "E.member.definition");
    auto data = it->second;
    if (data->specialized_static)
      return;
    if (def.tokens[def.member + 1].is(";") &&
        (data->constant ||
         (data->is_static && !data->inline_storage && data->init))) {
      // The class supplied the initializer. Check the type of the
      // namespace-scope declaration without scheduling a second initializer.
      Parser p(ctx, std::move(source));
      p.ns = scope_of(type->name);
      p.external_member = true;
      p.template_depth = template_depth;
      p.scopes = {std::move(binding), std::move(current)};
      p.specialization = outer->name;
      p.item();
      return;
    }
    if (ctx.static_definitions.contains(data) || !data->external)
      diagnostic(id.loc, "redefinition of '" + qualified + "'",
                 "E.decl.redefinition");
    ctx.static_definitions.emplace(
        data,
        StaticDefinition{DelayedBody{std::move(source),
                                     {std::move(binding), std::move(current)},
                                     scope_of(type->name),
                                     type->record,
                                     template_depth}});
    if (data->definition_requested)
      require_static(data, id.loc);
    return;
  }
  Parser p(ctx, std::move(source));
  p.ns = scope_of(type->name);
  p.external_member = true;
  p.template_depth = template_depth;
  bool expand = !binding.packs.empty();
  p.scopes.push_back(std::move(binding));
  p.scopes.push_back(std::move(current));
  if (member_class) {
    auto &id = def.tokens[def.member];
    auto path = type->name + "::" + id.text;
    auto found = ctx.names.find(path);
    if (found == ctx.names.end() || !found->second->object() ||
        found->second->record->enclosing != type->record ||
        found->second->plain->name != path)
      diagnostic(id.loc,
                 "no member class named '" + id.text + "' in '" + type->name +
                     "'",
                 "E.member.definition");
    if (found->second->record->explicit_specialization)
      return;
    p.owner = type->record;
    p.ns = scope_of(outer->name);
    p.specialization = outer->name;
    if (auto it = ctx.type_access.find(path); it != ctx.type_access.end())
      p.member_access = it->second.second;
    if (expand)
      p.expand_packs();
    p.record(SpecifierUse::Declaration);
    p.need(";");
  } else if (def.templated) {
    p.owner = type->record;
    p.template_decl();
  } else {
    p.specialization = outer->name;
    if (expand)
      p.expand_packs();
    p.item();
  }
  if (!p.done())
    p.error("trailing tokens after member definition");
}

// Only a placeholder needs its initializer to form the declaration.
// Explicitly typed static members can keep the initializer until use.
Ty Parser::constant_type(const Template &def, const DependentType &pattern,
                         Expr &auto_init, bool direct, Ty &replacement,
                         const Loc &loc) {
  auto type = require_input(pattern.substitute(
      ctx, def, scopes.back(), owner ? owner->type : nullptr, this));
  if (pattern.deduced())
    type = deduce_variable(type, auto_init, direct, replacement, loc);
  if (type->k == K::Void || type->k == K::RRef)
    diagnostic(loc, "invalid constexpr variable type");
  if (!type->ref())
    type = ty.qualify(type, true, type->is_volatile);
  complete_class(type, loc);
  if (type->incomplete() && !type->array())
    diagnostic(loc, "incomplete object type '" + type->name + "'");
  return type;
}

void Parser::initialize_constant(Variable &var, Expr init, bool direct) {
  // [dcl.array] The initializer supplies an omitted bound, including
  // when several clauses initialize a single aggregate element.
  var.type = array_bound(var.type, init, var.loc);
  if (var.type->incomplete())
    diagnostic(var.loc, "incomplete object type '" + var.type->name + "'");
  var.init =
      direct ? direct_list(var.type, init) : copy_initialize(var.type, init);
  if (var.type->scalar() && !var.type->member_function()) {
    if (auto c = try_constant(ctx, var.init, true); c && c->address.empty())
      var.folded = ctx.literal(var.loc, var.type->plain, c->bits);
  }
  var.external = false;
  static_initialize(ctx, var, true);
}

Variable *Parser::require_static(Variable *data, const Loc &use) {
  bool declaration_only = unevaluated || (discarded_use && !data->constant &&
                                          !data->type->is_const);
  if (!data->external || !data->owner ||
      (declaration_only && !data->type->incomplete()))
    return data;
  data->definition_requested = true;
  auto item = ctx.static_definitions.extract(data);
  if (!item)
    return data;
  auto &saved = item.mapped().declaration;
  Parser p(ctx, std::move(saved.tokens));
  p.ns = std::move(saved.ns);
  p.scopes = std::move(saved.scopes);
  p.template_depth = std::max(template_depth, saved.depth);
  p.specialization = saved.owner->name;
  p.external_member = true;
  try {
    if (saved.semantic_body) {
      p.owner = saved.owner;
      ValueSubstitution subst{ctx, *saved.semantic_def, p.scopes.back(),
                              nullptr, p.owner};
      p.initialize_constant(*data, subst.initializer(*saved.semantic_body),
                            saved.semantic_body->direct_init);
    } else if (item.mapped().in_class) {
      p.owner = saved.owner;
      p.member_access = data->access;
      p.static_initializer = data;
      p.declaration(true, true);
    } else {
      if (!p.scopes.front().packs.empty())
        p.expand_packs();
      p.item();
    }
    if (!p.done())
      p.error("trailing tokens after static member definition");
  } catch (Error &error) {
    note_instantiation(error, ctx.opt, use, data->name);
    throw;
  }
  return ctx.globals.at(data->name);
}
} // namespace cf::front
