#include "front/match.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
// [over.match.oper] A corresponding inequality declaration opts the
// equality function out of rewriting. Search in the scope designated by
// the first operand, which can hide an inherited inequality operator.
bool Parser::rewrite_target(Function *equal, Expr object, const Loc &loc) {
  string scope;
  if (equal->owner) {
    auto r = object->type->record;
    auto source = r->bases.empty() ? r : member_owner(r, "operator!=", loc);
    if (!source)
      return true;
    scope = source->name;
  } else
    scope = scope_of(equal->name);
  auto name = (scope.empty() ? "" : scope + "::") + "operator!=";
  if (equal->function_template) {
    auto it = ctx.generic.find(name);
    if (!equal->pattern || it == ctx.generic.end())
      return true;
    for (auto def : it->second)
      if (!later_member(def) && bool(def->owner) == bool(equal->owner) &&
          corresponding_templates(*equal->pattern, *def))
        return false;
    return true;
  }
  auto it = ctx.overloads.find(name);
  if (it == ctx.overloads.end())
    return true;
  auto object_matches = [&](Function *f) {
    if (f->method() != equal->method())
      return false;
    if (!f->method())
      return true;
    // Compare both declarations as members of the class being searched.
    auto type = [&](Function *fn) {
      if (fn->explicit_object())
        return fn->params.front()->type;
      auto base =
          ty.qualify(object->type->plain, fn->is_const, fn->is_volatile);
      return ty.ref(base, fn->ref_qualifier == K::RRef);
    };
    auto unqualified = [](Function *fn) {
      return fn->implicit_object() && fn->ref_qualifier == K::Void;
    };
    auto x = type(f), y = type(equal);
    if (unqualified(f) != unqualified(equal)) {
      if (x->ref())
        x = x->elem;
      if (y->ref())
        y = y->elem;
    }
    return x == y;
  };
  auto constraint = [&](Function *f) {
    auto found = ctx.member_constraints.find(f);
    if (found == ctx.member_constraints.end())
      return string{};
    auto tokens = found->second.clause.tokens;
    for (auto &t : tokens)
      for (size_t i = 0; i < f->params.size(); ++i)
        if (t.is(f->params[i]->name))
          t.text = "$A" + to_string(i);
    return render(tokens, true);
  };
  for (auto f : it->second) {
    if (later_member(f) || f->function_template ||
        f->variadic != equal->variadic ||
        f->constrained != equal->constrained || !object_matches(f))
      continue;
    if (std::ranges::equal(
            f->non_object_parameters(), equal->non_object_parameters(),
            [](auto a, auto b) { return a->type->plain == b->type->plain; }) &&
        (!f->constrained || constraint(f) == constraint(equal)))
      return false;
  }
  return true;
}

Expr Parser::overload_operator(const string &op, Expr first, Expr second,
                               Loc loc) {
  complete_class(first->type, loc);
  if (second)
    complete_class(second->type, loc);
  auto candidates = [&](const string &name, Expr left, Expr right) {
    Args operands{left}, rest;
    if (right) {
      operands.push_back(right);
      rest.push_back(right);
    }
    Overloads result;
    if (left->type && left->type->object()) {
      auto r = left->type->record;
      auto source = r->bases.empty() ? r : member_owner(r, name, loc);
      if (source)
        result = functions(source->name + "::" + name, rest, loc, nullptr,
                           nullptr, left);
    }
    // [over.match.oper] Without a class operand, a non-member
    // candidate must match an enum operand at its actual position.
    bool has_class = std::ranges::any_of(
        operands, [](Expr e) { return e->type && e->type->object(); });
    auto matches_enum = [&](Function *f) {
      for (size_t i = 0; i < operands.size() && i < f->params.size(); ++i) {
        auto t = operands[i]->type;
        auto p = f->params[i]->type;
        if (t && t->k == K::Enum && t->plain == (p->ref() ? p->elem : p)->plain)
          return true;
      }
      return false;
    };
    for (auto f : free_operators(name, operands, loc))
      if (!f->owner && (has_class || matches_enum(f)))
        result.push_back(f);
    return result;
  };
  auto name = "operator" + op;
  auto set = candidates(name, first, second);
  bool equality = op == "==" || op == "!=";
  bool ordering =
      op == "<" || op == ">" || op == "<=" || op == ">=" || op == "<=>";
  Rewrites rewrites;
  if (second && (equality || ordering)) {
    auto collect = [&](Expr a, Expr b) {
      auto more = candidates(equality ? "operator==" : "operator<=>", a, b);
      if (equality)
        std::erase_if(more, [&](auto f) { return !rewrite_target(f, a, loc); });
      return more;
    };
    if (op != "==" && op != "<=>")
      rewrites.forward = collect(first, second);
    rewrites.reverse = collect(second, first);
  }
  bool rewritten = !rewrites.forward.empty() || !rewrites.reverse.empty();
  if (set.empty() && !rewritten)
    return nullptr;
  // [over.built] The exact (E, E) comparison competes with
  // conversions to a class and with generic operators. A non-template
  // declaration with the same parameter list suppresses this candidate.
  Function builtin;
  Variable lhs{}, rhs{};
  if ((equality || ordering) && first->type && first->type->k == K::Enum &&
      second && second->type && first->type->plain == second->type->plain) {
    auto type = first->type->plain;
    auto replaces = [type](Function *f) {
      return !f->owner && !f->function_template && f->params.size() == 2 &&
             f->params[0]->type->plain == type &&
             f->params[1]->type->plain == type;
    };
    if (!std::ranges::any_of(set, replaces) &&
        !std::ranges::any_of(rewrites.forward, replaces) &&
        !std::ranges::any_of(rewrites.reverse, replaces)) {
      lhs.type = rhs.type = type;
      builtin.params = {&lhs, &rhs};
      set.push_back(&builtin);
    }
  }
  Args rest;
  if (second)
    rest.push_back(second);
  auto selected =
      best_overload(set, rest, first, true, rewritten ? &rewrites : nullptr);
  if (!selected) {
    auto failure = selected.error();
    if (failure.kind == OverloadFailure::NoMatch)
      return nullptr;
    if (failure.kind == OverloadFailure::Ambiguous)
      diagnostic(loc, "ambiguous overload for '" + name + "'",
                 "E.overload.ambiguous");
    diagnostic(loc, failure.deleted->deleted_diagnostic(name),
               "E.overload.deleted");
  }
  if (*selected == &builtin)
    return nullptr;
  if (rewrites.reversed)
    std::swap(first, second);
  auto f = *selected;
  Args arguments;
  if (!f->owner)
    arguments.push_back(first);
  if (second)
    arguments.push_back(second);
  auto result =
      invoke(f, std::move(arguments), f->owner ? first : nullptr, loc);
  if (!rewrites.selected)
    return result;
  if (equality) {
    if (f->result->k != K::Bool)
      diagnostic(loc, "a rewritten equality candidate must return bool",
                 "E.compare.equality");
    return op == "==" ? result : unary("!", result, loc);
  }
  auto zero = literal(loc, 0);
  return rewrites.reversed ? binary(op, zero, result, loc)
                           : binary(op, result, zero, loc);
}

void Parser::declare_comparison(Function *f) {
  auto loc = f->loc;
  auto invalid = [&] {
    diagnostic(loc, "invalid defaulted comparison parameter list",
               "E.compare.signature");
  };
  if (f->params.size() != (f->implicit_object() ? 1u : 2u) ||
      (f->implicit_object() &&
       (!f->is_const || f->is_volatile || f->ref_qualifier == K::RRef)))
    invalid();
  auto param = f->params.front()->type;
  auto type = param->ref() ? param->elem : param;
  if (!type->object() ||
      (param->ref() && (param->k != K::Ref || !type->is_const)) ||
      (f->implicit_object() && !param->ref()) ||
      (f->method() && type->record != f->owner) ||
      f->params.back()->type != param)
    invalid();
  if (f->name.ends_with("operator==") && f->result->k != K::Bool)
    diagnostic(loc, "defaulted equality must return bool", "E.compare.result");
  f->weak = !f->local;
  f->constant = true;
  type->record->comparisons.push_back(f);
  if (type->record->complete)
    define_comparisons(*type->record);
}

void Parser::define_comparisons(Record &record) {
  // [class.compare.default] A defaulted spaceship declares the matching
  // equality operation unless the class already declares an equality.
  auto pending = std::move(record.comparisons);
  size_t original = pending.size();
  for (size_t i = 0; i < original; ++i) {
    auto f = pending[i];
    if (!f->name.ends_with("operator<=>"))
      continue;
    auto name = f->name.substr(0, f->name.size() - 3) + "==";
    auto &set = ctx.overloads[name];
    if (std::ranges::any_of(set, [&](Function *candidate) {
          if (candidate->owner == &record)
            return true;
          if (candidate->params.size() != 2)
            return false;
          auto t = candidate->params.front()->type;
          return (t->ref() ? t->elem : t)->plain == record.type;
        }))
      continue;
    auto &eq = ctx.functions.emplace_back(*f);
    eq.name = name;
    eq.result = ty[K::Bool];
    eq.return_pattern = nullptr;
    eq.symbol = ctx.mangle(eq);
    set.push_back(&eq);
    if (eq.owner)
      record.methods.push_back(&eq);
    pending.push_back(&eq);
  }
  for (auto comparison : pending) {
    try {
      define_comparison(record, *comparison);
    } catch (const Error &error) {
      if (error.code != "E.type.binary" && error.code != "E.compare.operands" &&
          error.code != "E.overload.none" &&
          error.code != "E.overload.deleted" &&
          error.code != "E.overload.ambiguous" &&
          error.code != "E.type.conversion")
        throw;
      comparison->is_deleted = true;
    }
  }
}

void Parser::define_comparison(Record &record, Function &f) {
  auto loc = f.loc;
  if (record.is_union || std::ranges::any_of(record.fields, [](auto field) {
        return field->type->ref();
      })) {
    f.is_deleted = true;
    return;
  }
  bool equality = f.name.ends_with("operator==");
  bool deduced = f.result->k == K::Auto;
  Expr lhs;
  if (f.implicit_object()) {
    f.self = ctx.variable("this", ty.ptr(ty.qualify(record.type, true)), loc,
                          Storage::Parameter);
    lhs = deref(ctx.use(f.self, loc), loc);
  } else
    lhs = ctx.use(f.params[0], loc);
  auto rhs = ctx.use(f.params.back(), loc);
  auto local = [&](string name, Expr init) {
    auto var = ctx.variable(name, init->type, loc, Storage::Local);
    var->init = init;
    auto decl = ctx.make(N::Decl, loc, nullptr, {init});
    decl->var = var;
    return decl;
  };
  auto ret = [&](Expr value) {
    return ctx.make(N::Return, loc, nullptr, {value});
  };
  auto when = [&](Expr test, Expr value) {
    return ctx.make(N::If, loc, nullptr, {test, value, empty(loc)});
  };
  auto category_value = [&](string name) {
    auto it = ctx.globals.find(f.result->name + "::" + name);
    if (it == ctx.globals.end())
      diagnostic(loc, "missing comparison category constant",
                 "E.compare.result");
    return ctx.use(it->second, loc);
  };
  auto synthesize = [&](Expr x, Expr y) -> Expr {
    if (equality)
      return binary("==", x, y, loc);
    Expr cmp = nullptr;
    try {
      cmp = binary("<=>", x, y, loc);
    } catch (const Error &error) {
      if (deduced || error.code != "E.compare.operands")
        throw;
    }
    if (cmp)
      return deduced ? cmp : convert(cmp, f.result, Conversion::Explicit);
    // [class.spaceship] Only an explicitly specified comparison category
    // can synthesize an ordering from equality and strict less-than.
    auto greater = category_value("greater");
    if (f.result->name == "std::partial_ordering")
      greater = conditional(binary("<", y, x, loc), greater,
                            category_value("unordered"), loc);
    auto order = conditional(binary("<", x, y, loc), category_value("less"),
                             greater, loc);
    return conditional(binary("==", x, y, loc), category_value("equivalent"),
                       order, loc);
  };
  Ty common = nullptr;
  Args results;
  bool no_throw = true;
  // Keep array expansion as nested loops in HIR: even a large array has
  // constant code size and each comparison is sequenced before the next.
  std::function<Expr(Expr, Expr)> visit = [&](Expr x, Expr y) -> Expr {
    Depth guard(*this);
    if (x->type->array()) {
      auto index = local(".index", ctx.literal(loc, ty.size_type(), 0));
      auto i = ctx.use(index->var, loc);
      auto test =
          binary("<", i, ctx.literal(loc, ty.size_type(), x->type->count), loc);
      auto step = unary("++", i, loc);
      auto body = visit(deref(binary("+", x, i, loc), loc),
                        deref(binary("+", y, i, loc), loc));
      return ctx.make(N::For, loc, nullptr, {index, test, step, body});
    }
    auto comparison = synthesize(x, y);
    no_throw &= !can_throw(comparison);
    if (equality)
      return when(unary("!", boolean(comparison), loc),
                  ret(literal(loc, 0, K::Bool)));
    auto type = comparison->type->plain;
    if (type->name != "std::strong_ordering" &&
        type->name != "std::weak_ordering" &&
        type->name != "std::partial_ordering") {
      f.is_deleted = true;
      return empty(loc);
    }
    if (!common || type->name == "std::partial_ordering" ||
        (type->name == "std::weak_ordering" &&
         common->name == "std::strong_ordering"))
      common = type;
    auto cmp = local(".comparison", comparison);
    auto value = ctx.use(cmp->var, loc);
    auto result = ret(value);
    results.push_back(result);
    auto condition = binary("!=", value, literal(loc, 0), loc);
    return ctx.make(N::Block, loc, nullptr, {cmp, when(condition, result)});
  };
  Args body;
  for (auto field : record.fields) {
    auto sub = [&](Expr object) {
      auto type = ty.qualify(field->type,
                             object->type->is_const && !field->mutable_field);
      if (field->is_base)
        return base_cast(object, type, field->offset);
      auto e = ctx.make(N::Field, loc, type, {object}, field->name);
      e->var = field;
      e->lvalue = true;
      return e;
    };
    body.push_back(visit(sub(lhs), sub(rhs)));
  }
  if (f.is_deleted)
    return;
  if (equality)
    body.push_back(ret(literal(loc, 1, K::Bool)));
  else {
    if (deduced) {
      if (!common && !ctx.names.contains("std::strong_ordering"))
        diagnostic(loc, "defaulted three-way comparison needs <compare>",
                   "E.compare.header");
      f.result = common ? common : ctx.names.at("std::strong_ordering");
    }
    for (auto result : results)
      result->children[0] = convert(result->arg(), f.result);
    body.push_back(ret(category_value("equivalent")));
  }
  f.no_throw |= no_throw;
  f.body = ctx.make(N::Block, loc, nullptr, std::move(body));
}
} // namespace cf::front
