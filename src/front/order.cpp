#include "front/constraints.hpp"
#include "front/dependent.hpp"
#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
struct Mapping {
  Map<Tokens> tokens;
  // An inner mapping or a default may compute another constant using
  // one already converted by an enclosing concept-id.
  Map<Variable *> constants;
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

Tokens substitute(View expression, const Mapping &arguments,
                  bool atom = false) {
  Tokens result;
  bool qualified = false;
  for (auto &token : expression) {
    auto it = arguments.tokens.find(token.text);
    if (qualified || it == arguments.tokens.end())
      result.push_back(token);
    else if (atom) {
      // Compare individual mapping targets. Flattening an expression
      // A-B would conflate the pairs <X-Y,Z> and <X,Y-Z>.
      auto key = spelling(it->second);
      result.push_back(
          {Kind::Id, to_string(key.size()) + ":" + key, token.loc});
    } else
      result.insert(result.end(), it->second.begin(), it->second.end());
    qualified = token.is("::") || token.is(".") || token.is("->") ||
                (qualified && token.is("template"));
  }
  return result;
}

// Repeated use of a named concept retains the identity of the original
// atomic expression. Equal text written at two sites is not sufficient.
struct Normal {
  enum Kind { Atom, All, Any, Fold };
  Kind kind;
  const Token *origin = nullptr;
  string mapping;
  vector<Normal> parts;
  vector<string> packs;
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
  auto map_constant = [&](const Template &head, const Tokens &tokens,
                          const Mapping &arguments, const Template &target,
                          const TemplateParam &param,
                          Mapping &mapped) -> std::optional<Token> {
    // [temp.type] Fixed arguments compare after conversion to the
    // parameter type. An auto parameter also retains the deduced type.
    // Never evaluate a dependent expression with the call's arguments.
    if (tokens.empty() ||
        (!param.value_type &&
         !(param.declared.size() == 1 && param.declared.front().is("auto"))))
      return {};
    for (auto &tok : tokens)
      if (tok.is("...") || (arguments.tokens.contains(tok.text) &&
                            !arguments.constants.contains(tok.text)))
        return {};
    try {
      Parser input(ctx, tokens);
      input.ns = head.scope;
      input.owner = head.owner;
      input.scopes = head.environment;
      input.template_depth = template_depth + 1;
      if (!arguments.constants.empty())
        input.scopes.push_back({.vars = arguments.constants});
      auto expr = input.expression();
      if (!input.done() || !expr->type)
        return {};
      Parser binding(ctx, {});
      binding.template_depth = input.template_depth;
      binding.scopes.push_back({.vars = mapped.constants});
      string key;
      TemplateMatch{binding, target}.bind_value(param, param.name, expr,
                                                tokens.front().loc, key);
      if (!param.pack)
        mapped.constants[param.name] =
            binding.scopes.back().vars.at(param.name);
      return Token{Kind::Id, "$value(" + key + ")", tokens.front().loc};
    } catch (const Error &) {
      // Preserve the dependent spelling if this isolated expression
      // needs additional bindings. Satisfaction checks it separately.
      return {};
    }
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
        for (auto &param : def.params) {
          if (!param.pack)
            continue;
          for (size_t i = 0; i < body.size(); ++i)
            if (body[i].text == param.name && !pack_query(body, i)) {
              if (auto it = arguments.tokens.find(param.name);
                  it != arguments.tokens.end())
                names.push_back(spelling(it->second));
              break;
            }
        }
        return names;
      };
      auto names = packs(left);
      bool expand_left = !names.empty();
      if (!expand_left)
        names = packs(right);
      if (!names.empty()) {
        auto child = [&](View body) {
          return visit(visit, def, ConstraintForm::parse(body), arguments,
                       depth + 1);
        };
        Normal fold{Normal::Fold, nullptr, op.text};
        fold.packs = std::move(names);
        fold.parts.push_back(child(expand_left ? left : right));
        if (left.empty() || right.empty())
          return fold;
        Normal result{op.is("&&") ? Normal::All : Normal::Any};
        result.parts.push_back(expand_left ? std::move(fold) : child(left));
        result.parts.push_back(expand_left ? child(right) : std::move(fold));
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
      for (auto &path : lookup.paths(name)) {
        auto found = ctx.generic.find(path);
        if (found == ctx.generic.end() || found->second.empty())
          continue;
        auto &target = *found->second.front();
        if (!target.is_concept)
          break;
        auto args = lookup.template_args();
        if (!lookup.done())
          break;
        Mapping mapped;
        size_t i = 0;
        for (auto &param : target.params) {
          // [temp.constr.atomic] Compare the template arguments named by
          // the composed mapping, expanding aliases in their own lexical
          // context. Do not substitute the concrete call arguments here.
          auto project = [&](const Template &head, const Tokens &tokens,
                             const Mapping &bindings) {
            if (param.type && !param.template_params)
              return normalize_template_type(head, tokens, 0, &bindings.tokens);
            if (!param.type) {
              if (auto value = map_constant(head, tokens, bindings, target,
                                            param, mapped))
                return Tokens{std::move(*value)};
              // Substitution composes expression trees. Preserve grouping
              // before inserting a compound argument into another concept,
              // even when neither expression can be evaluated yet.
              if (tokens.size() > 1 && !tokens.back().is("...")) {
                auto expr = DependentValue::parse(ctx, head, tokens);
                if (expr && expr->right &&
                    (expr->op == "?:" ||
                     DependentValue::operation(expr->op, false)))
                  return substitute(expr->canonical_tokens(head), bindings);
              }
            }
            return substitute(tokens, bindings);
          };
          auto &value = mapped.tokens[param.name];
          if (param.pack) {
            for (; i < args.size(); ++i) {
              if (!value.empty())
                value.push_back({Kind::Punct, ",", target.loc});
              auto item = project(def, args[i], arguments);
              if (!item.empty() && item.back().is("..."))
                item.pop_back();
              value.insert(value.end(), item.begin(), item.end());
            }
          } else if (i < args.size())
            value = project(def, args[i++], arguments);
          else
            value = project(target, param.default_tokens(target), mapped);
        }
        const Tokens *tbody = &target.body;
        if (tbody->empty() && target.constraint_expr) {
          auto [it, fresh] = synthesized.try_emplace(&target);
          if (fresh)
            it->second = target.constraint_expr->canonical_tokens(target);
          tbody = &it->second;
        }
        return visit(visit, target, ConstraintForm::parse(*tbody), mapped,
                     depth + 1);
      }
    }
    return {Normal::Atom, source.data(),
            spelling(substitute(source, arguments, true))};
  };
  auto normalized = [&](const Template &def) {
    Mapping parameters;
    for (size_t i = 0; i < def.params.size(); ++i)
      parameters.tokens[def.params[i].name] = {
          {Kind::Id, "$" + to_string(i), def.loc}};
    Normal result{Normal::All};
    for (const Tokens *part : {&def.constraint, &def.trailing})
      if (!part->empty())
        result.parts.push_back(normalize(
            normalize, def, ConstraintForm::parse(*part), parameters, 0));
    return result;
  };
  auto left = normalized(a), right = normalized(b);
  Subsumption test{.loc = a.loc};
  bool forward = test.implies({&left}, {&right});
  if (comparison) {
    comparison.row()["normalized_nodes"] = unsigned(count);
    comparison.row()["subsumes"] = forward;
  }
  if (!forward || !strict)
    return comparison.satisfied(forward);
  bool reverse = test.implies({&right}, {&left});
  if (comparison)
    comparison.row()["reverse_subsumes"] = reverse;
  return comparison.satisfied(!reverse);
}
} // namespace cf::front
