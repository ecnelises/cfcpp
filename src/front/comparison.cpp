#include "front/parser.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
Expr Parser::overload_operator(const string &op, Expr first, Expr second,
                               Loc loc) {
  complete_class(first->type, loc);
  if (second)
    complete_class(second->type, loc);
  string name = "operator" + op;
  Args operands{first};
  Args rest;
  if (second) {
    operands.push_back(second);
    rest.push_back(second);
  }
  Overloads set;
  if (first->type && first->type->object()) {
    auto r = first->type->record;
    auto source = r->bases.empty() ? r : member_owner(r, name, loc);
    if (source)
      set = functions(source->name + "::" + name, rest, loc, nullptr, nullptr,
                      first);
  }
  for (auto f : free_operators(name, operands, loc))
    if (!f->owner)
      set.push_back(f);
  if (set.empty())
    return nullptr;
  auto selected = best_overload(set, rest, first);
  if (!selected && selected.error().kind == OverloadFailure::NoMatch)
    return nullptr;
  auto f = selected ? *selected : resolve(set, rest, first, loc, name);
  if (f->owner)
    return invoke(f, std::move(rest), first, loc);
  return invoke(f, std::move(operands), nullptr, loc);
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
      return deduced ? cmp : convert(cmp, f.result, true);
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
