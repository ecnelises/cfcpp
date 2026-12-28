#include "front/constraints.hpp"
#include "front/dependent.hpp"
#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
struct Mapping : NormalizedArguments {
  // A null entry denotes an unresolved concept template parameter.
  Map<const Template *> concepts;
  Map<vector<const Template *>> concept_packs;
};
using View = std::span<const Token>;

string spelling(View expression) {
  string result;
  for (auto &token : expression) {
    if (!result.empty())
      result += ' ';
    result += token.text;
  }
  return result;
}

string atomic_mapping(View expression, const Mapping &arguments) {
  Tokens result;
  bool qualified = false;
  for (auto &token : expression) {
    auto it = arguments.tokens.find(token.text);
    if (qualified || it == arguments.tokens.end())
      result.push_back(token);
    else {
      // Compare individual mapping targets. Flattening an expression
      // A-B would conflate the pairs <X-Y,Z> and <X,Y-Z>.
      auto key = spelling(it->second);
      result.push_back(
          {Kind::Id, to_string(key.size()) + ":" + key, token.loc});
    }
    qualified = token.is("::") || token.is(".") || token.is("->") ||
                (qualified && token.is("template"));
  }
  return spelling(result);
}

// Repeated use of a named concept retains the identity of the original
// atomic expression. Equal text written at two sites is not sufficient.
struct Normal {
  enum Kind { Atom, All, Any, Fold, Dependent };
  Kind kind;
  const Token *origin = nullptr;
  string mapping;
  vector<Normal> parts;
  vector<string> packs;

  bool eligible() const {
    if (kind == Dependent)
      return false;
    for (const auto &part : parts)
      if (!part.eligible())
        return false;
    return true;
  }
};
using Clause = vector<const Normal *>;

struct Subsumption {
  size_t budget = 131072;
  Loc loc;

  bool matches(const Normal &p, const Normal &q) {
    if (p.kind != q.kind || p.mapping != q.mapping)
      return false;
    if (p.kind == Normal::Atom)
      return p.origin == q.origin;
    auto common_pack = [&](const string &name) {
      return std::ranges::find(q.packs, name) != q.packs.end();
    };
    return p.kind == Normal::Fold && std::ranges::any_of(p.packs, common_pack) &&
           implies({&p.parts.front()}, {&q.parts.front()});
  }

  // [temp.constr.order] Expand disjunctive clauses on the left and
  // conjunctive clauses on the right lazily. A matching pair of atoms
  // proves the whole branch without constructing the cartesian product.
  bool implies(Clause left, Clause right) {
    if (!budget--)
      fail(loc, "constraint ordering limit exceeded",
           "E.constraint.complexity");
    auto flatten = [](Clause &clause, Normal::Kind kind) {
      Clause work;
      for (size_t i = 0; i < clause.size(); ++i) {
        auto part = clause[i];
        if (part->kind == kind) {
          for (auto &sub : part->parts)
            clause.push_back(&sub);
        } else
          work.push_back(part);
      }
      clause = std::move(work);
    };
    flatten(left, Normal::All);
    flatten(right, Normal::Any);
    for (auto p : left)
      for (auto q : right)
        if (matches(*p, *q))
          return true;
    for (bool split_left : {true, false}) {
      auto &clause = split_left ? left : right;
      for (auto &slot : clause) {
        if (slot->kind != (split_left ? Normal::Any : Normal::All))
          continue;
        auto choice = slot;
        for (auto &part : choice->parts) {
          slot = &part;
          if (!implies(left, right))
            return false;
        }
        return true;
      }
    }
    return false;
  }
};
} // namespace

// Build the same ordering context for calls and eligible special members.
// The declaration scopes retain bindings of enclosing template parameters.
Template member_constraint_pattern(const Loc &loc,
                                   const MemberConstraint &entry) {
  Template def;
  def.loc = loc;
  def.scope = entry.clause.ns;
  def.owner = entry.clause.owner;
  def.environment = entry.clause.scopes;
  def.trailing = entry.clause.tokens;
  return def;
}

bool Parser::more_constrained(const Template &a, const Template &b,
                              bool strict) const {
  SemanticEvent comparison(ctx, "constraint.order", "temp.constr.order", a.loc);
  if (comparison) {
    comparison.row()["other"] = b.loc.json();
    comparison.row()["strict"] = strict;
  }
  auto unconstrained = [](const Template &t) {
    return t.constraint.empty() && t.trailing.empty();
  };
  if (unconstrained(a) || unconstrained(b))
    return comparison.satisfied(unconstrained(b) &&
                                (!strict || !unconstrained(a)));
  size_t count = 0;
  std::unordered_map<const Template *, Tokens> synthesized;
  // [temp.constr.normal] Bind a concrete concept in the argument's
  // lexical context. Forwarding or a default can name a concept parameter
  // of the surrounding constraint. Do not use call-site substitutions.
  auto concept_argument = [&](const Template &head, const Tokens &tokens,
                              const Mapping &bindings,
                              const TemplateParam &param) -> const Template * {
    if (tokens.empty())
      return nullptr;
    if (tokens.size() == 1) {
      auto it = bindings.concepts.find(tokens.front().text);
      if (it != bindings.concepts.end())
        return it->second;
    }
    try {
      Parser input(ctx, tokens);
      input.ns = head.scope;
      input.owner = head.owner;
      input.scopes = head.environment;
      input.template_depth = template_depth + 1;
      auto type = input.template_argument(param);
      if (type && type->deduction && type->deduction->is_concept &&
          input.done())
        return type->deduction;
    } catch (const Error &) {
      // A dependent template name may require additional substitutions.
    }
    return nullptr;
  };
  auto normalize = [&](auto &&visit, const Template &def,
                       const ConstraintForm &form, const Mapping &arguments,
                       int depth) -> Normal {
    if (depth > 128 || ++count > 16384)
      diagnostic(def.loc, "constraint normalization limit exceeded",
                 "E.constraint.complexity");
    auto source = form.tokens;
    if (form.kind != ConstraintForm::Atom) {
      Normal result{form.kind == ConstraintForm::All ? Normal::All
                                                     : Normal::Any};
      for (auto &part : form.operands)
        result.parts.push_back(visit(visit, def, part, arguments, depth + 1));
      return result;
    }
    if (form.fold != std::dynamic_extent && ctx.opt.dialect.year >= 26) {
      // [temp.constr.normal] A binary fold combines an ordinary initializer
      // constraint with a unary fold. Only the pattern expands the pack.
      auto dots = form.fold;
      auto &op = source[dots ? dots - 1 : 1];
      auto left = dots ? source.first(dots - 1) : View{};
      auto right = dots + 1 < source.size() ? source.subspan(dots + 2) : View{};
      auto packs = [&](View body) {
        vector<string> names;
        auto collect = [&](const Template &head) {
          for (auto index : ConstraintForm::unexpanded_packs(head, body)) {
            auto &name = head.params[index].name;
            if (arguments.tokens.contains(name))
              names.push_back(name);
          }
        };
        collect(def);
        for (auto &scope : def.environment)
          if (scope.parameter_head)
            collect(*scope.parameter_head);
        return names;
      };
      auto names = packs(left);
      bool expand_left = !names.empty();
      if (!expand_left)
        names = packs(right);
      if (!names.empty()) {
        auto child = [&](View body, const Mapping &bindings) {
          return visit(visit, def,
                       ConstraintForm::parse(body, ctx.opt.dialect.year),
                       bindings, depth + 1);
        };
        auto pattern = expand_left ? left : right;
        auto kind = op.is("&&") ? Normal::All : Normal::Any;
        Normal fold{Normal::Fold, nullptr, op.text};
        // A known concept parameter pack expands into the individual
        // normalized constraints. Ordinary type and value parameters
        // keep the fold and its unexpanded pack identity.
        if (std::ranges::all_of(names, [&](const string &name) {
              return arguments.concept_packs.contains(name);
            })) {
          auto n = arguments.concept_packs.at(names.front()).size();
          for (auto &name : names)
            if (arguments.concept_packs.at(name).size() != n)
              diagnostic(def.loc, "concept packs have different lengths",
                         "E.template.pack");
          fold.kind = kind;
          fold.mapping.clear();
          auto element = arguments;
          for (auto &name : names)
            element.concept_packs.erase(name);
          for (size_t i = 0; i < n; ++i) {
            for (auto &name : names) {
              auto target = arguments.concept_packs.at(name)[i];
              element.concepts[name] = target;
              element.tokens[name] = {{Kind::Id, target->name, target->loc}};
            }
            fold.parts.push_back(child(pattern, element));
          }
        } else {
          for (auto &name : names)
            fold.packs.push_back(spelling(arguments.tokens.at(name)));
          fold.parts.push_back(child(pattern, arguments));
        }
        if (left.empty() || right.empty())
          return fold;
        Normal result{kind};
        result.parts.push_back(expand_left ? std::move(fold)
                                           : child(left, arguments));
        result.parts.push_back(expand_left ? child(right, arguments)
                                           : std::move(fold));
        return result;
      }
    }
    size_t open = 0;
    string name;
    while (open < source.size() && (source[open].id() || source[open].is("::")))
      name += source[open++].text;
    if (open && open < source.size() && source[open].is("<") &&
        (source.back().is(">") || source.back().is(">>"))) {
      Parser lookup(ctx, Tokens(source.begin() + open, source.end()));
      lookup.ns = def.scope;
      lookup.owner = def.owner;
      lookup.scopes = def.environment;
      const Template *named = nullptr;
      auto bound = arguments.concepts.find(name);
      if (bound != arguments.concepts.end())
        named = bound->second;
      else {
        for (auto &path : lookup.paths(name)) {
          auto found = ctx.generic.find(path);
          if (found == ctx.generic.end() || found->second.empty())
            continue;
          if (found->second.front()->is_concept)
            named = found->second.front();
          break;
        }
      }
      if (named || bound != arguments.concepts.end()) {
        auto args = lookup.template_args();
        if (!lookup.done())
          return {Normal::Atom, source.data(),
                  atomic_mapping(source, arguments)};
        if (!named)
          return {Normal::Dependent, source.data(),
                  atomic_mapping(source, arguments)};
        auto &target = *named;
        Mapping mapped;
        size_t i = 0;
        for (auto &param : target.params) {
          // [temp.constr.atomic] Compare the template arguments named by
          // the composed mapping, expanding aliases in their own lexical
          // context. Do not substitute the concrete call arguments here.
          TemplateMatch::Normalizer normalize{*this, def, &target, mapped};
          auto &value = mapped.tokens[param.name];
          if (param.template_kind == TemplateKind::Concept) {
            if (param.pack) {
              // A symbolic expansion has no fixed length. Preserve it as
              // a fold, distinct from a known pack of length zero.
              mapped.concepts[param.name] = nullptr;
              vector<const Template *> pack;
              bool fixed = true;
              for (size_t j = i; j < args.size(); ++j) {
                auto &arg = args[j];
                if (arg.size() == 2 && arg.back().is("...")) {
                  auto pos = arguments.concept_packs.find(arg.front().text);
                  if (pos == arguments.concept_packs.end()) {
                    fixed = false;
                    break;
                  }
                  pack.insert(pack.end(), pos->second.begin(),
                              pos->second.end());
                } else if (auto item =
                               concept_argument(def, arg, arguments, param))
                  pack.push_back(item);
                else {
                  fixed = false;
                  break;
                }
              }
              if (fixed)
                mapped.concept_packs.emplace(param.name, std::move(pack));
            } else {
              auto bound =
                  i < args.size()
                      ? concept_argument(def, args[i], arguments, param)
                      : concept_argument(target, param.default_tokens(target),
                                         mapped, param);
              mapped.concepts[param.name] = bound;
            }
          }
          if (param.pack) {
            auto &items = mapped.packs[param.name];
            for (; i < args.size(); ++i)
              normalize.append(args[i], arguments, &param, items);
            for (auto &item : items) {
              if (!value.empty())
                value.push_back({Kind::Punct, ",", target.loc});
              auto end = item.end();
              if (!item.empty() && item.back().is("..."))
                --end;
              value.insert(value.end(), item.begin(), end);
            }
          } else if (i < args.size())
            value = normalize.project(args[i++], arguments, &param);
          else {
            TemplateMatch::Normalizer defaults{*this, target, &target, mapped};
            value =
                defaults.project(param.default_tokens(target), mapped, &param);
          }
        }
        const Tokens *tbody = &target.body;
        if (tbody->empty() && target.constraint_expr) {
          auto [it, fresh] = synthesized.try_emplace(&target);
          if (fresh)
            it->second = target.constraint_expr->canonical_tokens(target);
          tbody = &it->second;
        }
        return visit(visit, target,
                     ConstraintForm::parse(*tbody, ctx.opt.dialect.year),
                     mapped, depth + 1);
      }
    }
    return {Normal::Atom, source.data(), atomic_mapping(source, arguments)};
  };
  auto normalized = [&](const Template &def) {
    Mapping parameters;
    enclosing_mappings(def, parameters);
    // A concept template parameter of an enclosing declaration is
    // still dependent for [temp.constr.order]. The bindings used for
    // satisfaction must not turn it into a concrete concept here.
    if (ctx.opt.dialect.year >= 26)
      for (auto &scope : def.environment) {
        // The parameter head also contains packs with zero bindings.
        if (scope.parameter_head)
          for (auto &param : scope.parameter_head->params)
            if (param.template_kind == TemplateKind::Concept)
              parameters.concepts.emplace(param.name, nullptr);
        for (auto &[name, head] : scope.template_heads)
          if (head->template_kind == TemplateKind::Concept)
            parameters.concepts.emplace(name, nullptr);
      }
    for (size_t i = 0; i < def.params.size(); ++i) {
      // A method template parameter can hide a static member.
      parameters.constants.erase(def.params[i].name);
      parameters.parameter_type(def.params[i]);
      parameters.tokens[def.params[i].name] = {
          {Kind::Id, "$" + to_string(i), def.loc}};
      parameters.tokens[def.params[i].name].front().template_parameter = true;
      if (def.params[i].template_kind == TemplateKind::Concept)
        parameters.concepts[def.params[i].name] = nullptr;
    }
    Normal result{Normal::All};
    for (const Tokens *part : {&def.constraint, &def.trailing})
      if (!part->empty())
        result.parts.push_back(normalize(
            normalize, def, ConstraintForm::parse(*part, ctx.opt.dialect.year),
            parameters, 0));
    return result;
  };
  auto left = normalized(a), right = normalized(b);
  Subsumption test{.loc = a.loc};
  // [temp.constr.order] A concept-dependent constraint is ineligible
  // for subsumption even when this specialization has a concrete argument.
  bool forward = left.eligible() && test.implies({&left}, {&right});
  if (comparison) {
    comparison.row()["normalized_nodes"] = unsigned(count);
    comparison.row()["subsumes"] = forward;
  }
  if (!forward || !strict)
    return comparison.satisfied(forward);
  bool reverse = right.eligible() && test.implies({&right}, {&left});
  if (comparison)
    comparison.row()["reverse_subsumes"] = reverse;
  return comparison.satisfied(!reverse);
}
} // namespace cf::front
