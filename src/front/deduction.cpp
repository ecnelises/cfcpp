#include "front/diagnostic.hpp"
#include "front/guide.hpp"
#include "front/match.hpp"
#include "front/partial.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
std::optional<std::pair<const Template *, Scope>>
Parser::select_specialization(const Template &primary,
                              const TemplateInstance &instance,
                              const string &key, Loc loc) {
  struct Candidate {
    const Template *pattern;
    Scope binding;
    int rank;
  };
  vector<Candidate> finalists;
  auto choices = ctx.generic.at(instance.name);
  auto trace = ctx.opt.specializations;
  unsigned attempt = 0;
  auto exact = instance.explicit_class;
  if (primary.variable)
    for (auto *candidate : choices)
      if (candidate->explicit_variable &&
          candidate->explicit_variable->key == key) {
        exact = candidate;
        break;
      }
  if (exact) {
    if (trace) {
      attempt = trace->begin(loc, key, primary.variable);
      trace->candidate(attempt, exact->loc, "viable");
      trace->finish(attempt, "explicit", exact->loc);
    }
    return std::pair{exact, Scope{}};
  }
  for (auto candidate : choices) {
    if (!candidate->partial)
      continue;
    if (trace && !attempt)
      attempt = trace->begin(loc, key, primary.variable);
    // A full specialization for another argument list cannot
    // participate in deduction or constrain the ordinary primary.
    TemplateMatch match{*this, *candidate};
    if (candidate->explicit_specialization ||
        !match.template_id(candidate->pattern, instance)) {
      if (attempt)
        trace->candidate(attempt, candidate->loc, "pattern-mismatch");
      continue;
    }
    Scope binding;
    Json substitution;
    if (attempt)
      match.last_substitution = &substitution;
    std::optional<Error> reason;
    if (!match.bind_partial(binding, loc, attempt ? &reason : nullptr)) {
      if (attempt)
        trace->candidate(attempt, candidate->loc,
                         reason ? "substitution-failed" : "binding-failed",
                         reason ? &*reason : nullptr, &substitution);
      continue;
    }
    if (!candidate->constraint.empty() || candidate->constraint_expr) {
      scopes.push_back(binding);
      bool accepts = satisfies(*candidate, key);
      leave();
      if (!accepts) {
        if (attempt)
          trace->candidate(attempt, candidate->loc, "constraints-unsatisfied",
                           nullptr, &substitution);
        continue;
      }
    }
    if (attempt)
      trace->candidate(attempt, candidate->loc, "viable", nullptr,
                       &substitution);
    finalists.push_back({candidate, std::move(binding), match.order});
  }
  if (finalists.empty()) {
    if (attempt)
      trace->finish(attempt, "primary", primary.loc);
    return std::nullopt;
  }
  auto better = [&](const Candidate &x, const Candidate &y) {
    auto &a = *x.pattern, &b = *y.pattern;
    if (a.params.empty() || b.params.empty())
      return a.params.empty() && !b.params.empty();
    if (auto order = order_specializations(*this, primary, a, b)) {
      if (*order != std::partial_ordering::equivalent)
        return *order == std::partial_ordering::greater;
    } else if (x.rank != y.rank)
      return x.rank > y.rank;
    return more_constrained(a, b);
  };
  for (auto &winner : finalists)
    if (std::ranges::all_of(finalists, [&](const auto &other) {
          return winner.pattern == other.pattern || better(winner, other);
        })) {
      if (attempt)
        trace->finish(attempt,
                      winner.pattern->params.empty() ? "explicit" : "partial",
                      winner.pattern->loc);
      return std::pair{winner.pattern, std::move(winner.binding)};
    }
  if (attempt)
    trace->finish(attempt, "ambiguous");
  diagnostic(loc, "ambiguous partial specialization of '" + key + "'",
             "E.template.ambiguous");
}

// [temp.inst] Forming a specialization and instantiating its definition
// are separate operations. Retain the canonical type and primary arguments
// for deduction, even before a matching partial specialization is declared.
Ty Parser::name_class(const Template &def, const string &key, Loc loc) {
  SemanticEvent event(ctx, "template.class.name", "temp.inst", loc, &def);
  if (event)
    event.row()["instance"] = key;
  if (auto existing = ctx.names.find(key); existing != ctx.names.end()) {
    event.entity(existing->second);
    event.finish("cached");
    return existing->second;
  }
  auto &r = ctx.records.emplace_back(key, loc);
  auto type = ty.add({K::Record, key});
  r.type = type;
  type->record = &r;
  type->unit_local = def.scope.contains("__anonymous") ||
                     (def.owner && def.owner->type->unit_local) ||
                     scopes.back().local_arguments;
  r.enclosing = def.owner;
  r.primary_template = &def;
  auto class_key = class_template_key(def);
  r.is_union = class_key == "union";
  r.is_class = class_key == "class";
  ctx.instances[type] = template_instance(def, scopes.back());
  ctx.names.emplace(key, type);
  ctx.type_instances.emplace(key, type);
  ctx.pending_classes.emplace(type,
                              ClassBinding{&def, std::move(scopes.back())});
  if (def.forward)
    ctx.waiting.classes[&def].push_back(type);
  event.entity(type);
  event.finish("pending");
  return type;
}

namespace {
// A nested type query can enter complete_class through a fresh parser.
// Keep the active depth across semantic substitution, source replay and
// delayed member definitions, including failed substitution probes.
struct ClassCompletion {
  int &depth;
  int saved;
  ClassCompletion(Context &ctx, int parent, const Loc &loc)
      : depth(ctx.class_instantiation_depth), saved(depth) {
    auto current = std::max(parent, saved);
    if (current > 96)
      fail(loc, "template instantiation depth exceeded", "E.template");
    depth = current + 1;
  }
  ~ClassCompletion() { depth = saved; }
};
} // namespace

void Parser::complete_class(Ty type, const Loc &loc) const {
  while (type && type->array())
    type = type->elem;
  if (!type || !type->object() || type->record->complete)
    return;
  type = type->plain;
  // [expr.const.reflect] An injected definition follows the evaluating
  // block. A template probe, including one reached by nested evaluation,
  // must neither see it nor consume a pending primary definition.
  if (ctx.reflections && ctx.reflections->evaluating &&
      ctx.reflections->evaluating->staged(type))
    return;
  if (auto it = ctx.pending_member_classes.find(type);
      it != ctx.pending_member_classes.end()) {
    ClassCompletion frame(
        ctx, std::max(template_depth, it->second.definition.depth), loc);
    auto pending = ctx.pending_member_classes.extract(it);
    SemanticEvent event(ctx, "template.member.complete", "temp.inst", loc);
    event.entity(type);
    if (event) {
      event.row()["instance"] = type->name;
      event.row()["declaration"] = type->record->loc.json();
    }
    auto &member = pending.mapped();
    auto &body = member.definition;
    Parser p(ctx, std::move(body.tokens));
    p.scopes = std::move(body.scopes);
    p.owner = body.owner;
    p.ns = std::move(body.ns);
    p.template_depth = frame.depth;
    p.specialization = std::move(member.specialization);
    p.member_access = member.access;
    try {
      if (member.semantic_class)
        p.instantiate_members(*body.semantic_def, *member.semantic_class,
                              *type->record);
      else {
        // The delayed tokens retain their original class positions.
        // Resume expansion after each member template in this class
        // with the same pack bindings and constraint patterns.
        p.packed_class = body.semantic_def;
        p.finish_record(type, type->record->loc, false, true, member.alignment);
      }
      for (auto &definition : member.members)
        p.define_member(*definition.definition, definition.outer,
                        std::move(definition.binding));
      event.finish("complete");
    } catch (Error &error) {
      event.reject(error);
      note_instantiation(error, ctx.opt, loc, type->name);
      throw;
    }
    return;
  }
  auto it = ctx.pending_classes.find(type);
  if (it == ctx.pending_classes.end())
    return;
  const auto *def = it->second.pattern;
  SemanticEvent event(ctx, "template.class.complete", "temp.inst", loc, def);
  event.entity(type);
  if (event)
    event.row()["instance"] = type->name;
  if (def->forward && ctx.generic.at(def->name).size() == 1) {
    event.finish("deferred");
    return;
  }
  ClassCompletion frame(ctx, template_depth, loc);
  // Remove the binding while resolving this specialization so recursive
  // references see its existing, still-incomplete type.
  auto entry = ctx.pending_classes.extract(it);
  auto &binding = entry.mapped().scope;
  Parser p(ctx, {});
  p.scopes = def->environment;
  p.scopes.push_back(std::move(binding));
  p.template_depth = frame.depth;
  p.ns = def->scope;
  p.owner = def->owner;
  // Failure during selection has not started the class definition. A
  // discarded probe must not consume the pending primary binding.
  auto index = p.scopes.size() - 1;
  auto choose = [&] {
    try {
      return p.select_specialization(*def, ctx.instances.at(type), type->name,
                                     loc);
    } catch (const Error &error) {
      binding = std::move(p.scopes[index]);
      ctx.pending_classes.insert(std::move(entry));
      event.reject(error);
      throw;
    }
  };
  auto choice = choose();
  if (event) {
    auto selected = choice ? choice->first : def;
    event.row()["selected"] = selected->loc.json();
    event.row()["selection"] = !choice                    ? "primary"
                               : selected->params.empty() ? "explicit"
                                                          : "partial";
  }
  if (choice ? choice->first->forward : def->forward) {
    // A completeness query (for example inside a requires expression)
    // can precede the definition. Keep the primary arguments available.
    entry.mapped().pattern = def;
    binding = std::move(p.scopes.back());
    ctx.pending_classes.insert(std::move(entry));
    event.finish("deferred");
    return;
  }
  auto &instance = ctx.instances.at(type);
  instance.from_primary = !choice;
  instance.explicit_specialization = choice && choice->first->params.empty();
  if (choice) {
    def = choice->first;
    p.scopes = def->environment;
    p.scopes.push_back(std::move(choice->second));
    p.ns = def->scope;
    p.owner = def->owner;
  }
  type->record->definition_point = def->definition_point;
  p.constrained = !def->constraint.empty();
  if (event) {
    event.row()["class_method"] =
        def->class_pattern ? "dependent-type" : "token-replay";
    if (def->class_pattern)
      event.row()["field_count"] = int(def->class_pattern->fields.size());
  }
  if (!def->class_pattern) {
    p.tokens = def->body;
    if (std::ranges::any_of(p.scopes,
                            [](const Scope &s) { return !s.packs.empty(); })) {
      p.packed_class = def;
      for (size_t i = 0; i < p.tokens.size(); ++i)
        p.tokens[i].class_position = unsigned(i + 1);
      p.expand_packs();
    }
  }
  try {
    p.instantiate_class(*def, type->name, loc);
    event.finish("complete");
  } catch (const Error &error) {
    event.reject(error);
    throw;
  }
}

Ty Parser::instantiate_class(const Template &def, const string &key, Loc loc) {
  SemanticEvent alias(ctx, def.alias ? "template.alias" : "", "temp.alias", loc,
                      &def);
  if (def.alias) {
    alias.application(key);
    if (auto cached = ctx.type_instances.find(key);
        cached != ctx.type_instances.end()) {
      if (alias)
        alias.row()["type"] = cached->second->name;
      alias.finish("cached");
      return cached->second;
    }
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
  if (def.record)
    scopes.back().parameter_head = &def;
  auto label = unqualified(def.name) + key.substr(def.name.size());
  if (def.alias_type) {
    auto &type = *def.alias_type;
    Ty t = nullptr;
    try {
      t = require_input(type.substitute(ctx, def, scopes.back(), nullptr, this));
    } catch (Error &error) {
      alias.reject(error, "substitution-failed");
      if (error.code == "E.static_assert")
        note_instantiation(error, ctx.opt, loc, key);
      throw;
    }
    declare_alias(label, t, def.alias_location, {});
    if (alias)
      alias.row()["type"] = t->name;
    alias.finish("substituted");
    return ctx.type_instances[key] = t;
  }
  if (!def.class_pattern)
    name_instance(def, key);
  // The ordinary members of an explicitly specialized class share
  // their symbols and definition rules with out-of-class definitions.
  if (def.record && def.partial && def.params.empty())
    specialization.clear();
  else
    specialization = key;
  try {
    if (def.class_pattern)
      instantiate_members(def, *def.class_pattern, *ctx.names.at(key)->record);
    else
      translation_unit();
  } catch (Error &error) {
    alias.reject(error, "substitution-failed");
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
  if (alias) {
    alias.row()["type"] = t->name;
    alias.finish("replayed");
  }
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
  auto qualify_result = [&](Ty t) {
    return ty.qualify(t, placeholder->is_const, placeholder->is_volatile,
                      placeholder->is_unaligned);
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
  bool designated = list_init && init->text == "designated";
  auto guides = DeductionGuide::collect(*this, def, args, designated, loc);
  if (designated)
    for (auto &arg : args)
      arg = arg->children.front();
  struct Candidate {
    string key;
    Scope bindings;
    vector<int> rank;
    vector<Ty> parameters;
    const Template *pattern;
    int order;
    bool explicit_guide, inherited, copy;
  };
  vector<Candidate> viable;
  auto consider = [&](vector<DeductionGuide> &set, const Args &supplied,
                      bool list_ctor) {
    for (auto &candidate : set) {
      auto &guide = candidate.pattern;
      auto &aliases = candidate.members;
      auto &head = candidate.head;
      auto visible = aliases.size();
      auto name = unqualified(candidate.source->name);
      Parser g(ctx, guide.body);
      // Keep parameter names in the declaration parsed for overload
      // resolution. In the deduction pattern they must never expand to
      // a class alias or constant with the same name.
      for (auto id : candidate.parameter_names)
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
          Parser p(ctx, alias.constant ? candidate.injected : alias.spelling);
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
            explicit_guide = g.constant_condition(g.expression());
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
          !params[supplied.size()]->has_initializer() && !candidate.aggregate)
        continue;
      for (size_t i = 0; i < supplied.size(); ++i) {
        auto type = i < params.size() ? params[i]->type : nullptr;
        types.push_back(type);
        ranks.push_back(
            type ? standard_rank(rank(supplied[i], type, true, RankUse::Candidate),
                                 supplied[i], type)
                 : 8);
      }
      if (std::ranges::any_of(ranks, [](int r) { return r >= 99; }))
        continue;
      for (auto i : used)
        if (!aliases[i].constant)
          g.scopes.back().names.write().erase(aliases[i].name);
      if (guide.guide || guide.constructor || candidate.source != &def) {
        try {
          key = candidate.result(g, def, loc);
        } catch (const Error &e) {
          if (!invalid_signature(e))
            throw;
          continue;
        }
        if (key.empty())
          continue;
      }
      viable.push_back({key, std::move(g.scopes.back()), std::move(ranks),
                        std::move(types), &guide, g.template_order,
                        explicit_guide, candidate.inherited, candidate.copy});
    }
  };
  // [over.match.list] The list itself is the single argument in phase
  // one. The first parameter may be a reference and every additional
  // parameter must have a default. Keep the original parameter spellings
  // for phase two since expanding dependent member aliases mutates them.
  auto single_specialization = [&] {
    if (designated || args.size() != 1 || !args[0]->type ||
        !args[0]->type->object())
      return false;
    std::unordered_set<Record *> seen;
    auto visit = [&](auto &&self, Record *r) -> bool {
      if (!seen.insert(r).second)
        return false;
      auto i = ctx.instances.find(r->type);
      if (i != ctx.instances.end() &&
          std::ranges::any_of(guides, [&](auto &guide) {
            return !guide.inherited && guide.source->name == i->second.name;
          }))
        return true;
      for (auto edge : r->bases)
        if (self(self, edge->type->record))
          return true;
      return false;
    };
    return visit(visit, args[0]->type->record);
  };
  vector<DeductionGuide> list_guides;
  if (list_init && !single_specialization()) {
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
      auto preference = compare_conversions(args[i], a.parameters[i], a.rank[i],
                                            b.parameters[i], b.rank[i]);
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
        if (*order == 0 &&
            (!x.constraint.empty() || !x.trailing.empty() ||
             !y.constraint.empty() || !y.trailing.empty()) &&
            constraint_parameters(*this, x, y)) {
          if (more_constrained(x, y))
            return true;
          if (more_constrained(y, x))
            return false;
        }
      } else if (a.order != b.order)
        return a.order > b.order;
    }
    // [over.match.best.general] With identical parameter types a
    // guide of the derived class wins over an inherited guide.
    if (a.inherited != b.inherited && a.parameters == b.parameters)
      return !a.inherited;
    if (x.guide != y.guide)
      return x.guide;
    if (a.copy != b.copy)
      return a.copy;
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
    Parser p(ctx, def.alias ? def.body : Tokens{});
    p.scopes.back() = std::move(candidate.bindings);
    if (def.alias && std::ranges::any_of(def.params, &TemplateParam::pack))
      p.expand_packs();
    auto type = def.alias ? p.instantiate_class(def, candidate.key, loc)
                          : p.name_class(def, candidate.key, loc);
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
