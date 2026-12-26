#include "front/constraints.hpp"
#include "front/dependent.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
using Mapping = Map<string>;
using View = std::span<const Token>;

string substitute(View expression, const Mapping &arguments) {
  string result;
  for (auto &token : expression) {
    if (!result.empty())
      result += ' ';
    auto it = arguments.find(token.text);
    result += it == arguments.end() ? token.text : it->second;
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
    return p.kind == Normal::Fold &&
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
    if (source.size() >= 3 &&
        (source.front().is("...") || source.back().is("...")) &&
        ctx.opt.dialect.year >= 26) {
      bool first = source.front().is("...");
      auto &op = source[first ? 1 : source.size() - 2];
      auto body = source.subspan(first ? 2 : 0, source.size() - 2);
      if (op.is("&&") || op.is("||")) {
        Normal result{Normal::Fold, nullptr, op.text};
        for (auto &param : def.params)
          if (param.pack &&
              std::ranges::find(body, param.name, &Token::text) != body.end())
            if (auto it = arguments.find(param.name); it != arguments.end())
              result.mapping += it->second;
        result.parts.push_back(visit(visit, def, ConstraintForm::parse(body),
                                     arguments, depth + 1));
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
          auto &value = mapped[param.name];
          if (param.pack) {
            for (; i < args.size(); ++i) {
              if (!value.empty())
                value += ',';
              auto item = substitute(args[i], arguments);
              if (item.ends_with(" ..."))
                item.resize(item.size() - 4);
              value += item;
            }
          } else if (i < args.size())
            value = substitute(args[i++], arguments);
          else
            value = substitute(param.fallback, mapped);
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
    return {Normal::Atom, source.data(), substitute(source, arguments)};
  };
  auto normalized = [&](const Template &def) {
    Mapping parameters;
    for (size_t i = 0; i < def.params.size(); ++i)
      parameters[def.params[i].name] = "$" + to_string(i);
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
