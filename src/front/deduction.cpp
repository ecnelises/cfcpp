#include "front/diagnostic.hpp"
#include "front/match.hpp"
#include "front/partial.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
std::optional<std::pair<const Template *, Scope>>
Parser::select_specialization(const TemplateInstance &instance,
                              const string &key, Loc loc) {
  vector<std::pair<const Template *, Scope>> finalists;
  int rank = -1;
  auto choices = ctx.generic.at(instance.name);
  for (auto candidate : choices) {
    if (!candidate->partial)
      continue;
    TemplateMatch match{*this, *candidate};
    if (!match.list(candidate->pattern, instance.args))
      continue;
    Scope binding;
    if (!match.bind_partial(binding, loc))
      continue;
    if (!candidate->constraint.empty()) {
      scopes.push_back(binding);
      bool accepts = satisfies(*candidate);
      leave();
      if (!accepts)
        continue;
    }
    int quality = candidate->params.empty()
                      ? INT_MAX
                      : 2 * match.order + !candidate->constraint.empty();
    if (quality > rank) {
      rank = quality;
      finalists.clear();
    }
    if (quality == rank)
      finalists.emplace_back(candidate, std::move(binding));
  }
  if (finalists.empty())
    return std::nullopt;
  for (auto &winner : finalists)
    if (std::ranges::all_of(finalists, [&](auto &other) {
          return winner.first == other.first ||
                 more_constrained(*winner.first, *other.first);
        }))
      return std::move(winner);
  diagnostic(loc, "ambiguous partial specialization of '" + key + "'",
             "E.template.ambiguous");
}

// [temp.inst] Forming a specialization and instantiating its definition
// are separate operations. Retain the canonical type and primary arguments
// for deduction, even before a matching partial specialization is declared.
Ty Parser::name_class(const Template &def, const string &key, Loc loc) {
  if (auto existing = ctx.names.find(key); existing != ctx.names.end())
    return existing->second;
  auto &r = ctx.records.emplace_back(key, loc);
  auto type = ty.add({K::Record, key});
  r.type = type;
  type->record = &r;
  r.enclosing = def.owner;
  for (auto &token : def.body) {
    if (token.is("class") || token.is("struct") || token.is("union")) {
      r.is_union = token.is("union");
      r.is_class = token.is("class");
      break;
    }
  }
  ctx.instances[type] = template_instance(def, scopes.back());
  ctx.names.emplace(key, type);
  ctx.type_instances.emplace(key, type);
  ctx.pending_classes.emplace(type,
                              ClassBinding{&def, std::move(scopes.back())});
  return type;
}

void Parser::complete_class(Ty type, const Loc &loc) const {
  if (!type || !type->object() || type->record->complete)
    return;
  type = type->plain;
  auto it = ctx.pending_classes.find(type);
  if (it == ctx.pending_classes.end())
    return;
  const auto *original = it->second.pattern;
  const auto *def = original;
  if (def->forward) {
    auto &patterns = ctx.generic.at(def->name);
    for (auto candidate : patterns)
      if (candidate->record && !candidate->partial)
        def = candidate;
    if (def->forward && patterns.size() == 1)
      return;
  }
  if (template_depth > 96)
    fail(loc, "template instantiation depth exceeded", "E.template");
  // Remove the binding while resolving this specialization so recursive
  // references see its existing, still-incomplete type.
  auto entry = ctx.pending_classes.extract(it);
  auto &binding = entry.mapped().scope;
  if (def != original) {
    // The definition may give the original parameter names a permutation
    // or replace unnamed parameters. Rename all entries simultaneously.
    auto old = std::move(binding);
    binding = {};
    for (size_t i = 0; i < def->params.size(); ++i) {
      const auto &from = original->params[i].name;
      const auto &to = def->params[i].name;
      if (auto it = old.names.find(from); it != old.names.end())
        binding.names[to] = it->second;
      if (auto it = old.vars.find(from); it != old.vars.end())
        binding.vars[to] = it->second;
      if (auto it = old.packs.find(from); it != old.packs.end()) {
        binding.packs[to] = it->second;
        for (auto &name : it->second.names) {
          if (old.names.contains(name))
            binding.names[name] = old.names.at(name);
          if (old.vars.contains(name))
            binding.vars[name] = old.vars.at(name);
        }
      }
    }
  }
  Parser p(ctx, {});
  p.scopes = def->environment;
  p.scopes.push_back(std::move(binding));
  p.template_depth = template_depth + 1;
  p.ns = def->scope;
  p.owner = def->owner;
  auto choice =
      p.select_specialization(ctx.instances.at(type), type->name, loc);
  if (choice ? choice->first->forward : def->forward) {
    // A completeness query (for example inside a requires expression)
    // can precede the definition. Keep the primary arguments available.
    entry.mapped().pattern = def;
    binding = std::move(p.scopes.back());
    ctx.pending_classes.insert(std::move(entry));
    return;
  }
  if (choice) {
    def = choice->first;
    p.scopes = def->environment;
    p.scopes.push_back(std::move(choice->second));
    p.ns = def->scope;
    p.owner = def->owner;
  }
  p.constrained = !def->constraint.empty();
  p.tokens = def->body;
  if (std::ranges::any_of(def->params, &TemplateParam::pack))
    p.expand_packs();
  p.instantiate_class(*def, type->name, loc);
}

Ty Parser::instantiate_class(const Template &def, const string &key, Loc loc) {
  if (def.alias) {
    if (auto cached = ctx.type_instances.find(key);
        cached != ctx.type_instances.end())
      return cached->second;
  }
  ns = def.scope;
  owner = def.owner;
  // A nested specialization retains its enclosing class for lookup.
  // Its hidden friends belong to the innermost enclosing namespace.
  for (auto r = owner; r; r = r->enclosing)
    ns = scope_of(r->name);
  member_access = def.access;
  auto bindings = std::move(scopes.back());
  scopes = def.environment;
  scopes.push_back(std::move(bindings));
  auto label = unqualified(def.name) + key.substr(def.name.size());
  for (auto &token : tokens)
    if (token.is(unqualified(def.name))) {
      token.text = label;
      break;
    }
  specialization = key;
  try {
    translation_unit();
  } catch (Error &error) {
    if (error.code == "E.static_assert" ||
        (def.record && invalid_signature(error)))
      note_instantiation(error, ctx.opt, loc, key);
    throw;
  }
  if (!ctx.names.contains(key))
    diagnostic(loc, "failed to instantiate '" + key + "'");
  auto t = ctx.names.at(key);
  if (def.record && t->object() && t->record->complete)
    register_class_members(def, t);
  return ctx.type_instances[key] = t;
}

bool Parser::deduction_guide() {
  size_t start = pos;
  if (take("explicit") && is("("))
    group("(", ")");
  auto name = qualify(peek().text);
  if (!ctx.generic.contains(name) ||
      !std::ranges::any_of(ctx.generic.at(name),
                           [](auto t) { return t->record; })) {
    pos = start;
    return false;
  }
  auto first = pop();
  group("(", ")");
  if (!take("->")) {
    pos = start;
    return false;
  }
  if (!is(first.text) || !is("<", 1))
    diagnostic(peek().loc,
               "deduction guide must name a specialization of '" + name + "'",
               "E.template.guide");
  pop();
  template_args();
  need(";");
  auto &def = ctx.templates.emplace_back();
  def.name = name;
  def.loc = first.loc;
  def.scope = scope_name();
  def.guide = true;
  def.body.assign(tokens.begin() + start, tokens.begin() + pos);
  ctx.generic[name].push_back(&def);
  return true;
}

namespace {
struct GuideMember {
  string name;
  Tokens spelling;
  bool constant = false;
};

struct Guide {
  Template pattern;
  size_t visible_members = 0;
  Tokens head;
  vector<size_t> parameter_names;
};

// [temp.local], [over.match.class.deduct] The fictional function is
// formed in namespace scope. Spell out the current specialization when
// the injected class name denotes a type in its parameter list.
Tokens injected_type(const Template &def, const string &name, const Loc &loc) {
  Tokens result{{Kind::Id, name, loc}, {Kind::Punct, "<", loc}};
  for (auto &p : def.params) {
    if (result.size() > 2)
      result.push_back({Kind::Punct, ",", loc});
    result.push_back({Kind::Id, p.name, loc});
    if (p.pack)
      result.push_back({Kind::Punct, "...", loc});
  }
  result.push_back({Kind::Punct, ">", loc});
  return result;
}
void expand_injected(Tokens &tokens, const Tokens &type) {
  auto &name = type.front().text;
  Tokens result;
  size_t start = 0;
  for (size_t i = 0; i < tokens.size(); ++i) {
    if (!tokens[i].is(name) ||
        (i + 1 < tokens.size() && tokens[i + 1].is("<")) ||
        (i && (tokens[i - 1].is("::") || tokens[i - 1].is(".") ||
               tokens[i - 1].is("->"))))
      continue;
    result.insert(result.end(), tokens.begin() + start, tokens.begin() + i);
    result.insert(result.end(), type.begin(), type.end());
    start = i + 1;
  }
  if (start) {
    result.insert(result.end(), tokens.begin() + start, tokens.end());
    tokens = std::move(result);
  }
}

// [over.match.class.deduct] A member alias in a constructor parameter
// does not make that parameter a non-deduced context. Walk declarations
// backwards to resolve aliases of earlier aliases. Keep the real types
// for overload resolution after the class arguments have been deduced.
vector<size_t> expand_members(Tokens &body, const vector<GuideMember> &aliases,
                              size_t visible, const Template &guide) {
  vector<size_t> used;
  for (size_t j = visible; j > 0; --j) {
    auto &alias = aliases[j - 1];
    if (std::ranges::find(guide.params, alias.name, &TemplateParam::name) !=
        guide.params.end())
      continue;
    Tokens expanded;
    size_t start = 0;
    for (size_t i = 1; i < body.size(); ++i) {
      if (!body[i].is(alias.name) || body[i - 1].is("::") ||
          body[i - 1].is(".") || body[i - 1].is("->"))
        continue;
      if (body.size() + expanded.size() + alias.spelling.size() > 65536)
        fail(body[i].loc, "deduction guide alias expansion limit exceeded",
             "E.template");
      // Qualifiers in 'const Ptr &' apply to the whole pointer type.
      auto before = i;
      if (alias.spelling.back().is("*"))
        while (before > start && (body[before - 1].is("const") ||
                                  body[before - 1].is("volatile")))
          --before;
      expanded.insert(expanded.end(), body.begin() + start,
                      body.begin() + before);
      expanded.insert(expanded.end(), alias.spelling.begin(),
                      alias.spelling.end());
      expanded.insert(expanded.end(), body.begin() + before, body.begin() + i);
      start = i + 1;
    }
    if (!start)
      continue;
    expanded.insert(expanded.end(), body.begin() + start, body.end());
    used.push_back(j - 1);
    body = std::move(expanded);
  }
  std::ranges::reverse(used);
  return used;
}
} // namespace

Ty Parser::deduce_class(Ty placeholder, Expr init, Loc loc, bool copy) {
  if (template_depth > 96)
    diagnostic(loc, "template instantiation depth exceeded");
  auto &def = *placeholder->deduction;
  auto name = unqualified(def.name);
  auto qualify_result = [&](Ty t) {
    return ty.qualify(t, placeholder->is_const, placeholder->is_volatile);
  };
  Args args;
  bool list_init =
      init && init->kind == N::Init && !init->type && init->text != "direct";
  if (init) {
    if (init->kind == N::Init && !init->type)
      args = init->children;
    else
      args = {init};
  }
  if (args.size() == 1 && args[0]->type && args[0]->type->object() &&
      args[0]->type->record->name.starts_with(def.name + "<"))
    return qualify_result(args[0]->type->plain);

  auto injected = injected_type(def, name, loc);
  vector<GuideMember> aliases;
  vector<Guide> guides;
  for (auto t : ctx.generic.at(def.name))
    if (t->guide)
      guides.push_back({*t});
  bool user_guides = !guides.empty();
  auto implicit = [&](Tokens signature) {
    auto &guide = guides.emplace_back(def);
    guide.pattern.record = false;
    guide.pattern.body = std::move(signature);
    guide.visible_members = aliases.size();
  };

  // Form implicit candidates from the uninstantiated member declarations.
  // Keep the original parameter spelling for deduction and overload ranking.
  Parser scan(ctx, def.body);
  while (!scan.done() && !scan.is("{"))
    scan.pop();
  Tokens fields{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
  bool designated = list_init && init->text == "designated";
  size_t supplied_fields = 0;
  bool has_ctor = false;
  if (scan.take("{")) {
    while (!scan.done() && !scan.is("}")) {
      if (scan.take(";"))
        continue;
      if (scan.is(":", 1) &&
          (scan.is("public") || scan.is("private") || scan.is("protected"))) {
        scan.pos += 2;
        continue;
      }
      // Attributes on a data member do not become part of its type in
      // the fictional function's parameter list.
      scan.attributes();
      auto start = scan.pos;
      bool field = true;
      Template member;
      if (scan.take("template")) {
        field = false;
        member.loc = scan.peek().loc;
        scan.template_parameters(member);
        if (scan.is("requires"))
          scan.add_constraint(member, scan.requires_clause());
      }
      size_t end = start;
      Tokens specifier;
      while (!scan.done() && !scan.is("}") && !scan.is(";")) {
        if (scan.is("static") || scan.is("using") || scan.is("template") ||
            scan.is("friend") || scan.is("typedef"))
          field = false;
        if (scan.is("explicit")) {
          specifier.push_back(scan.pop());
          if (scan.is("(")) {
            auto condition = scan.group("(", ")", true);
            specifier.insert(specifier.end(), condition.begin(),
                             condition.end());
          }
          continue;
        }
        if (scan.is("(")) {
          if (scan.pos > start && scan.tokens[scan.pos - 1].is(name) &&
              (scan.pos == start + 1 || !scan.tokens[scan.pos - 2].is("~"))) {
            has_ctor = true;
            Tokens sig = std::move(specifier);
            sig.push_back(scan.tokens[scan.pos - 1]);
            auto params = scan.group("(", ")", true);
            expand_injected(params, injected);
            size_t offset = sig.size() + 1;
            sig.insert(sig.end(), params.begin(), params.end());
            implicit(std::move(sig));
            if (!aliases.empty()) {
              auto forms =
                  split_arguments(Tokens(params.begin() + 1, params.end() - 1));
              for (auto &form : forms) {
                auto next = offset + form.size() + 1;
                form.erase(std::ranges::find(form, "=", &Token::text),
                           form.end());
                auto id = parameter_id(form);
                if (id != form.size())
                  guides.back().parameter_names.push_back(offset + id);
                offset = next;
              }
            }
            if (scan.take("noexcept") && scan.is("("))
              scan.group("(", ")");
            if (scan.is("requires"))
              guides.back().pattern.trailing = scan.requires_clause();
            if (!member.params.empty()) {
              // Deduce both parameter lists, but instantiate the class with
              // only its own arguments. Keep the priority of an implicit guide.
              auto &guide = guides.back().pattern;
              guide.constructor = true;
              guide.params.insert(guide.params.end(), member.params.begin(),
                                  member.params.end());
              guides.back().head = std::move(member.constraint);
              auto &out = guide.body;
              out.push_back({Kind::Punct, "->", loc});
              out.insert(out.end(), injected.begin(), injected.end());
              out.push_back({Kind::Punct, ";", loc});
            }
          } else
            scan.group("(", ")");
          field = false;
          continue;
        }
        if (scan.is("{")) {
          if (!end || end == start)
            end = scan.pos;
          scan.group("{", "}");
          break;
        }
        if (scan.is("=") && end == start)
          end = scan.pos;
        scan.pop();
      }
      if (end == start)
        end = scan.pos;
      auto first = scan.tokens.begin() + start;
      auto last = scan.tokens.begin() + scan.pos;
      if (last - first >= 4 && first->is("using") && first[1].id() &&
          first[2].is("="))
        aliases.push_back({first[1].text, Tokens(first + 3, last)});
      if (last - first >= 3 && first->is("typedef") && last[-1].id())
        aliases.push_back({last[-1].text, Tokens(first + 1, last - 1)});
      // A static constant in a nested template-id is a non-deduced
      // expression. Qualify it for matching, then look up its declaration
      // only when this candidate's class parameters have been deduced.
      auto init_pos = scan.tokens.begin() + end;
      if (end > start && end < scan.pos && init_pos[-1].id() &&
          (init_pos->is("=") || init_pos->is("{")) &&
          std::ranges::find(first, init_pos, "static", &Token::text) !=
              init_pos) {
        auto qualified = injected;
        qualified.push_back({Kind::Punct, "::", loc});
        qualified.push_back(init_pos[-1]);
        aliases.push_back({init_pos[-1].text, std::move(qualified), true});
      }
      // [over.match.class.deduct] Each initializer contributes one
      // parameter. Designated initialization can skip earlier members,
      // including members whose types depend on default template arguments.
      if (field && end > start && supplied_fields < args.size() &&
          (!designated ||
           scan.tokens[end - 1].is(args[supplied_fields]->text))) {
        ++supplied_fields;
        if (fields.size() > 2)
          fields.push_back({Kind::Punct, ",", loc});
        fields.insert(fields.end(), scan.tokens.begin() + start,
                      scan.tokens.begin() + end);
      }
      scan.take(";");
    }
  }
  if (!has_ctor && (!user_guides || args.empty())) {
    if (designated)
      for (auto &arg : args)
        arg = arg->children.front();
    fields.push_back({Kind::Punct, ")", loc});
    implicit(std::move(fields));
  }

  for (auto &alias : aliases)
    expand_injected(alias.spelling, injected);
  struct Candidate {
    string key;
    Scope bindings;
    vector<int> rank;
    vector<Ty> parameters;
    const Template *pattern;
    int order;
    bool explicit_guide;
  };
  vector<Candidate> viable;
  auto consider = [&](vector<Guide> &set, const Args &supplied,
                      bool list_ctor) {
    for (auto &[guide, visible, head, parameter_names] : set) {
      Parser g(ctx, guide.body);
      // Keep parameter names in the declaration parsed for overload
      // resolution. In the deduction pattern they must never expand to
      // a class alias or constant with the same name.
      for (auto id : parameter_names)
        guide.body[id].text = "$P" + to_string(id);
      auto used = expand_members(guide.body, aliases, visible, guide);
      if (visible && (!head.empty() || !guide.trailing.empty())) {
        Tokens predicates{{Kind::Punct, "(", loc}};
        predicates.insert(predicates.end(), head.begin(), head.end());
        predicates.insert(predicates.end(), guide.trailing.begin(),
                          guide.trailing.end());
        auto extra = expand_members(predicates, aliases, visible, guide);
        used.insert(used.end(), extra.begin(), extra.end());
        std::ranges::sort(used);
        used.erase(std::unique(used.begin(), used.end()), used.end());
      }
      g.template_depth = template_depth + 1;
      g.ns = guide.scope;
      g.scopes = guide.environment;
      g.push();
      if (list_ctor && std::ranges::none_of(guide.body, [](auto &t) {
            return t.is("initializer_list");
          }))
        continue;
      string key;
      bool variadic = false;
      bool explicit_guide = false;
      Vars params;
      try {
        key = g.bind(guide, {}, supplied, loc, *this);
        if (key.empty())
          continue;
        for (auto i : used) {
          auto &alias = aliases[i];
          Parser p(ctx, alias.constant ? injected : alias.spelling);
          p.ns = g.ns;
          p.scopes = g.scopes;
          p.template_depth = g.template_depth;
          // The spelling of a member alias is stored independently of
          // the guide signature, so expand its packs after deduction too.
          p.expand_packs();
          auto type = p.type_id();
          if (alias.constant) {
            p.complete_class(type, loc);
            g.owner = type->record;
          } else
            g.scopes.back().names[alias.name] = type;
        }
        auto satisfied = [&](const Tokens &condition, bool trailing) {
          Parser p(ctx, condition);
          p.ns = g.ns;
          p.owner = g.owner;
          p.scopes = g.scopes;
          p.template_depth = g.template_depth;
          if (trailing) {
            p.push();
            for (auto v : params)
              p.declare(v);
          }
          p.expand_packs();
          return p.constraint_expression(p.tokens);
        };
        // [over.match.class.deduct] Check the class constraints first,
        // then the constructor's head and finally its trailing clause.
        if (!head.empty()) {
          if (!satisfied(head, false))
            continue;
          add_constraint(guide, head);
        }
        g.specialization = key;
        if (g.take("explicit")) {
          explicit_guide = true;
          if (g.take("(")) {
            explicit_guide = constant(ctx, g.boolean(g.expression()));
            g.need(")");
          }
          if (copy && !list_init && explicit_guide)
            continue;
        }
        g.need(name);
        g.need("(");
        params = g.parameters(variadic);
        if (!guide.trailing.empty() && !satisfied(guide.trailing, true))
          continue;
      } catch (const Error &e) {
        if (!invalid_signature(e))
          throw;
        continue;
      }
      vector<int> ranks;
      vector<Ty> types;
      if (list_ctor) {
        if (params.empty() ||
            (params.size() > 1 && !params[1]->has_initializer()))
          continue;
        auto first = params[0]->type;
        auto list = first->ref() ? first->elem->plain : first->plain;
        if (!list->object() ||
            !list->name.starts_with("std::initializer_list<"))
          continue;
      }
      if (supplied.size() > params.size() && !variadic)
        continue;
      if (supplied.size() < params.size() &&
          !params[supplied.size()]->has_initializer() &&
          (has_ctor || guide.guide))
        continue;
      for (size_t i = 0; i < supplied.size(); ++i) {
        auto type = i < params.size() ? params[i]->type : nullptr;
        types.push_back(type);
        ranks.push_back(
            type ? standard_rank(rank(supplied[i], type), supplied[i], type)
                 : 8);
      }
      if (std::ranges::any_of(ranks, [](int r) { return r >= 99; }))
        continue;
      for (auto i : used)
        if (!aliases[i].constant)
          g.scopes.back().names.erase(aliases[i].name);
      if (guide.guide || guide.constructor) {
        // [temp.deduct] Defaults and the trailing return type belong to
        // the immediate context of the fictional function. Substitute the
        // class arguments now, but instantiate only the winning class body.
        g.need("->");
        g.need(name);
        auto arguments = g.template_args();
        if (g.is("requires"))
          g.requires_clause();
        g.need(";");
        Parser target(ctx, {});
        target.template_depth = g.template_depth;
        target.scopes = g.scopes;
        target.ns = def.scope;
        target.push();
        try {
          key = target.bind(def, std::move(arguments), {}, loc, g);
        } catch (const Error &e) {
          if (!invalid_signature(e))
            throw;
          continue;
        }
        if (key.empty())
          continue;
        g.scopes.back() = std::move(target.scopes.back());
      }
      viable.push_back({key, std::move(g.scopes.back()), std::move(ranks),
                        std::move(types), &guide, g.template_order,
                        explicit_guide});
    }
  };
  // [over.match.list] The list itself is the single argument in phase
  // one. The first parameter may be a reference and every additional
  // parameter must have a default. Keep the original parameter spellings
  // for phase two since expanding dependent member aliases mutates them.
  vector<Guide> list_guides;
  if (list_init) {
    list_guides = guides;
    // An empty list selects a viable default constructor first. If
    // there is none, even {} can supply an initializer_list argument.
    if (args.empty())
      consider(guides, args, false);
    if (viable.empty()) {
      consider(list_guides, {init}, true);
      if (!viable.empty())
        args = {init};
    }
  }
  if (viable.empty() && (!list_init || !args.empty()))
    consider(guides, args, false);
  auto better = [&](const Candidate &a, const Candidate &b) {
    bool less = false;
    for (size_t i = 0; i < a.rank.size(); ++i) {
      if (a.rank[i] > b.rank[i])
        return false;
      if (a.rank[i] < b.rank[i]) {
        less = true;
        continue;
      }
      auto x = a.parameters[i], y = b.parameters[i];
      if (!x || !y || a.rank[i] == 4)
        continue;
      if (better_pointer_conversion(args[i], y, x))
        return false;
      if (better_pointer_conversion(args[i], x, y)) {
        less = true;
        continue;
      }
      auto preference = order_references(x, y);
      if (preference < 0)
        return false;
      less |= preference > 0;
    }
    if (less)
      return true;
    // [over.match.best.general] Order the fictional functions before
    // breaking ties by the origin of a deduction guide.
    const auto &x = *a.pattern, &y = *b.pattern;
    if (x.params.empty() != y.params.empty())
      return x.params.empty();
    if (!x.params.empty()) {
      if (auto order = order_call_templates(*this, x, y, args.size())) {
        if (*order > 0 || *order < 0)
          return *order > 0;
        if (*order == 0) {
          if (more_constrained(x, y))
            return true;
          if (more_constrained(y, x))
            return false;
        }
      } else if (a.order != b.order)
        return a.order > b.order;
    }
    if (x.guide != y.guide)
      return x.guide;
    return !x.constructor && y.constructor;
  };
  for (auto &candidate : viable) {
    if (!std::ranges::all_of(viable, [&](auto &b) {
          return &candidate == &b || better(candidate, b);
        }))
      continue;
    if (copy && candidate.explicit_guide)
      diagnostic(
          loc, "copy-list-initialization selected an explicit deduction guide",
          "E.init.explicit");
    Parser p(ctx, {});
    p.scopes.back() = std::move(candidate.bindings);
    auto type = p.name_class(def, candidate.key, loc);
    complete_class(type, loc);
    return qualify_result(type);
  }
  diagnostic(loc,
             "class template argument deduction " +
                 string(viable.empty() ? "failed" : "is ambiguous") + " for '" +
                 def.name + "'",
             "E.template.deduction");
}
} // namespace cf::front
