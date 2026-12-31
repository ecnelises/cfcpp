#include "front/calling.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"

namespace cf::front {
// [expr.call] Apply the same default argument promotions to direct calls,
// calls through function pointers and calls through member pointers.
Expr Parser::default_promotion(Expr argument) {
  if (!argument->type || argument->type->k == K::Void)
    diagnostic(argument->loc, "invalid argument for ellipsis", "E.va.argument");
  auto e = decay(argument);
  auto t = e->type;
  if (t->k == K::Float)
    return convert(e, ty[K::Double]);
  if (t->k == K::Null)
    return convert(e, ty.ptr(ty[K::Void]));
  if (t->integral() || (t->k == K::Enum && !t->scoped))
    return convert(e, ty.promote(e));
  if (t->object()) {
    // The cfcpp class calling convention uses an independent argument
    // object. Non-trivial classes are conditionally supported.
    if (!unevaluated && (!transfer_for(t, false, false, true).trivial ||
                         !transfer_for(t, false, true, false).trivial ||
                         !destruction_of(t).trivial))
      diagnostic(e->loc, "non-trivial class argument in ellipsis",
                 "E.unsupported.va.class");
    return initialize(t->plain, e);
  }
  return e;
}

Expr Parser::variable_arguments(Loc loc) {
  bool microsoft = pop().is("__va_start");
  need("(");
  auto op = microsoft ? string("__start") : identifier().text;
  if (!microsoft)
    need(",");
  auto list = [&](bool source) {
    auto e = expression(2);
    if (microsoft) {
      // The x64 vadefs.h macro already takes the address of the char*
      // cursor. Use the native VaStart operation even when no C++
      // library has declared std::va_list.
      auto p = decay(e);
      if (!p->type || p->type->plain != ty.ptr(ty.ptr(ty[K::Char])))
        diagnostic(loc, "expected a pointer to a va_list object", "E.va.list");
      return p;
    }
    Ty expected = lookup_type("std::va_list");
    if (!expected || !e->type)
      diagnostic(loc, "expected a va_list", "E.va.list");
    if (expected->array()) {
      // Array parameters have already been adjusted to pointers. A local
      // list expression undergoes the same array-to-pointer conversion.
      auto pointer = decay(e);
      if (pointer->type->plain == ty.decay(expected))
        return pointer;
    } else if (e->type->plain == expected && e->lvalue &&
               (source || !e->type->is_const)) {
      return address(e, loc);
    }
    diagnostic(loc, "expected a va_list object", "E.va.list");
  };
  Args args{list(false)};
  Ty type = ty[K::Void];
  bool invalid_last = false;
  if (op == "__start") {
    if (!fn || !fn->variadic)
      diagnostic(loc, "va_start requires a variadic function", "E.va.context");
    if (microsoft || ctx.opt.dialect.year < 26) {
      // The second operand is not evaluated. Even a parameter with an
      // overloaded unary & must work as the final named parameter.
      need(",");
      ++unevaluated;
      auto last = expression(2);
      --unevaluated;
      if (fn->params.empty() || last->kind != N::Name ||
          last->var != fn->params.back())
        invalid_last = true;
      else {
        auto t = last->var->type;
        invalid_last = t->ref() || t->k == K::Float || t->k == K::Null ||
                       (t->number() && ty.promote(t) != t->plain);
      }
    }
  } else if (op == "__copy") {
    need(",");
    args.push_back(list(true));
  } else if (op == "__arg" || op == "__string") {
    need(",");
    type = type_id();
    if (type->incomplete() || type->array() || type->ref() ||
        type->k == K::Void || type->k == K::Fn)
      diagnostic(loc, "va_arg requires a complete object type", "E.va.type");
    type = type->plain;
    if (op == "__string" &&
        (!type->ptr() || !type->elem->is_const || type->elem->is_volatile ||
         (type->elem->k != K::Char && type->elem->k != K::WChar)))
      diagnostic(loc, "expected a pointer to const char or const wchar_t",
                 "E.va.type");
  } else if (op != "__end")
    diagnostic(loc, "unknown va_list operation", "E.va.operation");
  need(")");
  auto result = ctx.make(N::VarArgs, loc, type, std::move(args), op);
  result->bits = invalid_last;
  return result;
}

int Lower::variable_arguments(Expr e) {
  int list = value(e->arg());
  int source = e->text == "__copy" ? value(e->arg(1)) : 0;
  b.loc = e->loc;
  if (e->text == "__start")
    return b.emit(ir::VaStart, ir::Void, {list}, e->bits);
  if (e->text == "__end")
    return b.emit(ir::VaEnd, ir::Void, {list});
  if (e->text == "__copy")
    return b.emit(ir::VaCopy, ir::Void, {list, source});
  auto t = e->type;
  auto pt = CallingConvention{module.target}.parameter(t);
  int argument =
      b.emit(ir::VaArg, pt, {list}, e->text == "__string", 0, t->name);
  if (!t->indirect_value())
    return argument;
  // A prvalue result cannot alias an argument later read through va_copy.
  int result = allocate(t);
  if (pt == ir::Ptr)
    b.emit(ir::Copy, ir::Void, {result, argument}, t->size());
  else
    b.emit(ir::Store, ir::Void, {result, argument});
  temps.push_back({result, t, e});
  return result;
}
} // namespace cf::front
