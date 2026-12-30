#include "front/parser.hpp"
#include "front/reference.hpp"

namespace cf::front {
namespace {
string_view category(Expr expr) {
  if (!expr->type)
    return expr->kind == N::Init ? "list" : "overload-set";
  return expr->lvalue ? "lvalue" : expr->xvalue ? "xvalue" : "prvalue";
}

// [expr.const.const] A converted constant expression permits a subset
// of standard conversions. Inspect the actual operand after overload
// selection, user-defined conversion and array or function decay.
bool constant_conversion(Context &ctx, Expr value, Ty to) {
  auto from = value->type;
  if (from->plain == to->plain)
    return true;
  if (from->real() || to->real()) {
    if (!from->real() || !to->real() || ctx.opt.dialect.year < 26)
      return false;
    if (from->ir_type() == to->ir_type())
      return true;
    auto c = try_constant(ctx, value);
    if (!c)
      return false;
    auto converted =
        ir::evaluate(ir::Cast, from->ir_type(), to->ir_type(), c->bits);
    if (!converted)
      return false;
    auto back =
        ir::evaluate(ir::Cast, to->ir_type(), from->ir_type(), *converted);
    return back && *back == c->bits;
  }
  if (to->ptr() || to->member() || to->k == K::Null) {
    if (from->k == K::Null || similar_types(from, to))
      return true;
    // Ordinary conversion still verifies the function signature and
    // exception specification. A member pointer cannot change its owner.
    if (to->ptr() && to->elem->k == K::Fn)
      return (from->ptr() && from->elem->k == K::Fn) ||
             (from->object() && from->record->captureless);
    return to->member_function() && from->member_function() &&
           from->record == to->record;
  }
  return true;
}
} // namespace

// A conversion can decay an operand, select a function, recursively
// convert its result and bind a reference. Keep one event for each
// request. No observation performs lookup or computes a rank again.
struct Parser::ConversionEvent : SemanticEvent {
  Json::Array steps;

  ConversionEvent(Context &ctx, Expr source, Ty target, Conversion mode,
                  bool unevaluated)
      : SemanticEvent(ctx,
                      mode != Conversion::Explicit &&
                              mode != Conversion::StaticCast &&
                              source->type != target
                          ? "conversion.implicit"
                          : "",
                      target->ref() ? "dcl.init.ref" : "conv", source->loc) {
    if (*this) {
      row()["source_category"] = category(source);
      if (source->type)
        row()["source_type"] = source->type->name;
      row()["target_type"] = target->name;
      row()["contextual_bool"] = mode == Conversion::Condition ||
                                 mode == Conversion::ConstantCondition;
      if (mode == Conversion::Direct || mode == Conversion::DirectList ||
          mode == Conversion::CopyList)
        row()["initialization"] = mode == Conversion::Direct ? "direct"
                                  : mode == Conversion::DirectList
                                      ? "direct-list"
                                      : "copy-list";
      row()["unevaluated"] = unevaluated;
    }
  }

  void step(string_view kind, string_view rule,
            const Function *function = nullptr) {
    if (!*this)
      return;
    auto &item = steps.emplace_back(Json{{"kind", kind}, {"rule", rule}});
    if (function) {
      item["function"] = function->name;
      item["declaration"] = function->loc.json();
    }
  }

  void scalar(Expr expr, Ty target, int rank) {
    if (!*this)
      return;
    auto type = expr->type;
    if (expr->lvalue || expr->xvalue)
      step("lvalue-to-rvalue", "conv.lval");
    if (type->plain == target->plain)
      return;
    if (target->k == K::Bool && type->k == K::Null)
      step("null-to-bool", "dcl.init");
    else if (target->k == K::Bool)
      step("boolean", "conv.bool");
    else if (target->member())
      step(expr->null_constant() ? "null-member-pointer" : "member-pointer",
           "conv.mem");
    else if (target->ptr()) {
      if (expr->null_constant())
        step("null-pointer", "conv.ptr");
      else if (type->ptr() && type->elem->k == K::Fn &&
               target->elem->k == K::Fn)
        step("function-pointer", "conv.fctptr");
      else if (type->ptr() && target->elem->k == K::Void &&
               type->elem->k != K::Void)
        step("pointer-to-void", "conv.ptr");
      else
        step("qualification", "conv.qual");
    } else if (type->number() && target->number()) {
      if (type->real() != target->real())
        step("floating-integral", "conv.fpint");
      else if (target->real()) {
        if (rank == 1)
          step("floating-promotion", "conv.fpprom");
        else
          step("floating-conversion", "conv.double");
      } else if (rank == 1)
        step("integral-promotion", "conv.prom");
      else
        step("integral-conversion", "conv.integral");
    }
  }
};

Expr Parser::convert(Expr e, Ty to, Conversion mode) {
  Depth guard(*this);
  if (!e || !to)
    error("missing operand or type");
  ConversionEvent trace(ctx, e, to, mode, unevaluated != 0);
  if (!trace)
    return apply_conversion(e, to, mode, trace);
  try {
    auto result = apply_conversion(e, to, mode, trace);
    trace.row()["steps"] = std::move(trace.steps);
    trace.finish("converted");
    return result;
  } catch (const Error &error) {
    trace.row()["steps"] = std::move(trace.steps);
    trace.reject(error);
    throw;
  }
}

Expr Parser::apply_conversion(Expr e, Ty to, Conversion mode,
                              ConversionEvent &trace) {
  bool named = mode == Conversion::StaticCast;
  bool explicit_cast = named || mode == Conversion::Explicit;
  bool converted = mode == Conversion::ConvertedConstant ||
                   mode == Conversion::ConstantCondition;
  // Both kinds of contextual bool conversion consider explicit
  // conversion functions. The constant form also checks the conversion
  // from the selected function's result.
  bool direct = mode != Conversion::ConvertedConstant &&
                mode != Conversion::Implicit && mode != Conversion::CopyList;
  bool list = mode == Conversion::DirectList || mode == Conversion::CopyList;
  if (e->kind == N::Init && !e->type) {
    trace.step("list-initialization", "dcl.init.list");
    auto init = initialize(to, e, true);
    if (!explicit_cast && init->kind == N::Construct && init->fn &&
        init->fn->explicit_ctor)
      diagnostic(e->loc, "explicit constructor in copy-list-initialization",
                 "E.init.explicit");
    return init;
  }
  auto convert_object = [&](Ty target, bool direct_init) -> Expr {
    auto loc = e->loc;
    if (direct_init) {
      auto result = construct(target, {e}, loc);
      trace.step("converting-constructor", "class.conv.ctor", result->fn);
      return result;
    }
    bool has_constructors = false;
    auto selected = select_initialization(e, target, false, &has_constructors);
    if (!selected) {
      if (auto f = selected.error().deleted)
        diagnostic(loc, f->deleted_diagnostic(f->name), "E.overload.deleted");
      if (selected.error().kind == OverloadFailure::Ambiguous)
        diagnostic(loc, "ambiguous conversion to '" + target->name + "'",
                   "E.overload.ambiguous");
      if (!has_constructors)
        diagnostic(loc, "no converting constructor for '" + target->name + "'",
                   "E.type.conversion");
      diagnostic(loc,
                 "no viable conversion from '" +
                     (e->type ? e->type->name : string("overload set")) +
                     "' to '" + target->name + "'",
                 "E.overload.none");
    }
    auto f = *selected;
    if (!f->ctor) {
      trace.step("conversion-function", "class.conv.fct", f);
      // [dcl.init.general] The result directly initializes the destination.
      // A glvalue can thus select an explicit copy or move constructor.
      auto result = invoke(f, {}, e, loc);
      if (!result->lvalue && !result->xvalue &&
          result->type->plain == target->plain)
        return result;
      return construct(target, {result}, loc);
    }
    trace.step("converting-constructor", "class.conv.ctor", f);
    return invoke_constructor(*target->record, f, {e}, loc);
  };
  if (!e->type && (e->kind == N::Function || e->kind == N::Address ||
                   e->kind == N::MemberAddress)) {
    auto dest = to->ref() ? to->elem : to;
    if (dest->object()) {
      // Let the selected constructor resolve its argument against the
      // parameter type. Indirect reference binding copy-initializes a
      // temporary even when the reference is initialized directly.
      auto value = convert_object(dest, explicit_cast && !to->ref());
      return to->ref() ? convert(value, to) : value;
    }
    auto f = select_address(e, to);
    if (!f) {
      if (e->kind == N::MemberAddress && !(to->ref() ? to->elem : to)->ptr())
        diagnostic(e->loc, "cannot select an overloaded member function",
                   "E.member.address");
      diagnostic(e->loc, "target type does not select a unique function",
                 "E.overload.address");
    }
    trace.step("overload-selection", "over.over", f);
    e = resolved_address(e, f);
  }
  if (!e->type)
    diagnostic(e->loc, "cannot convert an unresolved expression");
  auto loc = e->loc;
  if (to->k == K::Void && explicit_cast)
    return ctx.make(N::Cast, loc, to, {e});
  // [expr.static.cast] A reference downcast precedes direct-initialization.
  // A constructor accepting the base (even a deleted one) must not replace
  // the derived object by a temporary. An xvalue permits only D&& here.
  if (explicit_cast && to->ref() && e->type->object() && to->elem->object() &&
      e->type->plain != to->elem->plain &&
      (e->lvalue || (e->xvalue && to->k == K::RRef)) &&
      (!named || includes_cv(to->elem, e->type))) {
    auto dest = to->elem;
    complete_class(dest, loc);
    auto derived = dest->record;
    auto base = e->type->record;
    // [expr.cast] A C-style cast may reverse an inaccessible base
    // conversion. Ambiguity and virtual inheritance still prevent it.
    int down =
        named ? base_offset(derived, base) : derived->offset_to(base, false);
    if (down < -1)
      diagnostic(loc, "ambiguous or inaccessible base in reference cast",
                 named ? "E.cast.static" : "E.class.conversion");
    if (down >= 0) {
      if (derived->virtual_at(down, base))
        diagnostic(loc, "static downcast through a virtual base",
                   "E.cast.virtual-base");
      auto n = base_cast(e, dest, -down);
      n->lvalue = to->k == K::Ref;
      n->xvalue = !n->lvalue;
      return n;
    }
  }
  if (e->type->object() && (!to->object() || explicit_cast)) {
    auto result = to->ref() ? select_initialization(e, to, direct)
                            : select_conversion(e, to, direct);
    if (result) {
      auto f = *result;
      if (f->ctor) {
        trace.step("converting-constructor", "class.conv.ctor", f);
        return convert(invoke_constructor(*to->elem->record, f, {e}, loc), to);
      }
      trace.step("conversion-function", "class.conv.fct", f);
      return convert(invoke(f, {}, e, loc), to,
                     converted ? mode
                     : list    ? Conversion::CopyList
                               : Conversion::Implicit);
    }
    if (!to->object()) {
      if (auto f = result.error().deleted)
        diagnostic(loc, f->deleted_diagnostic(f->name), "E.overload.deleted");
      if (result.error().kind == OverloadFailure::Ambiguous)
        diagnostic(loc, "ambiguous conversion to '" + to->name + "'",
                   "E.overload.ambiguous");
    }
  }
  if (list || converted)
    check_narrowing(to, e);
  if (to->ref()) {
    Ty t = to->elem;
    if (t->k == K::Fn)
      use_function(e, loc);
    int cost = rank(e, to);
    if (mode == Conversion::Explicit && cost >= 99 && !e->bit_field()) {
      // [expr.cast] Try qualification and class adjustments before
      // reinterpretation. An unambiguous base may be inaccessible here.
      // Neither reinterpret_cast nor a final const_cast creates a copy.
      auto from = e->type;
      if (e->lvalue || e->xvalue) {
        auto bind = [&](Expr object, const char *kind) {
          auto result = ctx.make(N::Cast, loc, t, {object}, kind);
          result->lvalue = to->k == K::Ref || t->k == K::Fn;
          result->xvalue = !result->lvalue;
          return result;
        };
        if (similar_types(from, t)) {
          trace.step("qualification", "expr.const.cast");
          return bind(e, "const");
        }
        if (from->object() && t->object()) {
          complete_class(t, loc);
          auto up = from->record->offset_to(t->record, false);
          auto down = t->record->offset_to(from->record, false);
          if (up == -2 || down == -2)
            diagnostic(loc, "ambiguous base in cast", "E.class.conversion");
          if (up >= 0 || down >= 0) {
            if (down >= 0 && t->record->virtual_at(down, from->record))
              diagnostic(loc, "static downcast through a virtual base",
                         "E.cast.virtual-base");
            trace.step("base-adjustment", "expr.cast");
            return bind(base_cast(e, t, up >= 0 ? up : -down), "reference");
          }
        }
        trace.step("reinterpretation", "expr.reinterpret.cast");
        return bind(e, "reinterpret");
      }
      if (to->k == K::Ref && (!t->is_const || t->is_volatile))
        diagnostic(loc, "cannot cast a prvalue to '" + to->name + "'",
                   "E.type.reference");
    }
    if (named && cost >= 99 && !static_reference(e, to))
      diagnostic(loc,
                 "invalid static_cast from '" + e->type->name + "' to '" +
                     to->name + "'",
                 "E.cast.static");
    if (cost >= 99 && !explicit_cast)
      diagnostic(loc,
                 "cannot bind '" + to->name + "' to '" + e->type->name + "'",
                 "E.type.reference");
    if (e->bit_field()) {
      if (to->k == K::Ref && (!t->is_const || t->is_volatile))
        diagnostic(loc, "cannot bind a mutable reference to a bit-field",
                   "E.bitfield.reference");
      // A const reference observes a temporary copy of the field.
      trace.step("bit-field-copy", "dcl.init.ref");
      e = ctx.make(N::Cast, loc, e->type->plain, {e}, "value");
    }
    // C++20 allows a known-bound array to bind to a reference to an
    // unknown-bound array. Keep the bound for temporary materialization.
    if (t->array() && !t->count && e->type->array())
      t = ty.array(t->elem, e->type->count, loc);
    // [dcl.init.ref] A reference-compatible glvalue retains its
    // identity, including a function that loses noexcept. Materializing
    // a converted pointer copy here would lose later writes.
    if ((e->lvalue || e->xvalue) && e->type->plain != t->plain &&
        ((similar_types(e->type, t) && qualification_conversion(e->type, t)) ||
         function_compatible(ty, e->type, t))) {
      if (t->k == K::Fn)
        trace.step("function-pointer", "conv.fctptr");
      else
        trace.step("qualification", "conv.qual");
      auto qualified = ctx.make(N::Cast, loc, t, {e}, "reference");
      qualified->lvalue = e->lvalue;
      qualified->xvalue = e->xvalue;
      e = qualified;
    } else if (e->type->plain != t->plain)
      e = convert(e, t, mode);
    if (!e->lvalue && !e->xvalue) {
      // [conv.rval] The conversion may itself produce the prvalue.
      trace.step("materialization", "conv.rval");
      require_destructor(t, loc);
      e = ctx.make(N::Construct, loc, t, {e}, "temporary");
      e->xvalue = true;
    }
    trace.step("reference-binding", "dcl.init.ref");
    if (explicit_cast) {
      auto n = ctx.make(N::Cast, loc, t, {e}, "reference");
      n->lvalue = to->k == K::Ref || t->k == K::Fn;
      n->xvalue = !n->lvalue;
      return n;
    }
    return e;
  }
  // Constructor overload resolution can bind a reference to the source
  // array or function. Parameter conversion performs decay when needed.
  if (!to->object()) {
    auto operand = e;
    e = decay(e);
    if (operand != e) {
      if (operand->type->array())
        trace.step("array-to-pointer", "conv.array");
      else
        trace.step("function-to-pointer", "conv.func", operand->fn);
    }
  }
  Ty from = e->type;
  if (converted && !constant_conversion(ctx, e, to))
    diagnostic(loc,
               "conversion from '" + from->name + "' to '" + to->name +
                   "' is not permitted in a converted constant expression",
               "E.type.constant-conversion");
  bool pointer_pair = to->ptr() && from->ptr();
  Ty src = pointer_pair ? from->elem : from;
  Ty dst = pointer_pair ? to->elem : to;
  if (src->object() && dst->object() && src->plain != dst->plain) {
    // Determine the subobject displacement before falling back to
    // conversion ranking. A later viable conversion alone would lose it.
    complete_class(src, loc);
    if (explicit_cast)
      complete_class(dst, loc);
    int delta = base_offset(src->record, dst->record);
    if (named && pointer_pair && !includes_cv(dst, src))
      diagnostic(loc, "static_cast drops a base or derived pointer qualifier",
                 "E.cast.static");
    if (delta >= 0 &&
        (!pointer_pair || explicit_cast || includes_cv(dst, src))) {
      if (trace) {
        if (pointer_pair && (e->lvalue || e->xvalue))
          trace.step("lvalue-to-rvalue", "conv.lval");
        trace.step("derived-to-base",
                   pointer_pair ? "conv.ptr" : "class.derived");
        trace.steps.back()["offset"] = delta;
      }
      return base_cast(e, to, delta);
    }
    if (explicit_cast) {
      int down = base_offset(dst->record, src->record);
      if (down >= 0 && dst->record->virtual_at(down))
        diagnostic(loc, "static downcast through a virtual base",
                   "E.cast.virtual-base");
      if (down >= 0)
        return base_cast(e, to, -down);
    }
    if (delta < -1)
      diagnostic(loc, "ambiguous or inaccessible base '" + dst->name + "'",
                 "E.class.conversion");
  }
  if (to->object() && from->plain == to->plain)
    return e;
  if (to->k == K::Bool)
    if (auto pointer = lambda_pointer_type(from)) {
      trace.step("lambda-to-pointer", "expr.prim.lambda.closure");
      return convert(lambda_pointer(e, pointer), to);
    }
  if (from->object() && from->record->captureless && to->ptr() &&
      to->elem->k == K::Fn) {
    trace.step("lambda-to-pointer", "expr.prim.lambda.closure");
    return lambda_pointer(e, to);
  }
  if (to->object())
    return convert_object(to, explicit_cast);
  if (from->member() || to->member()) {
    auto result = convert_member(e, to, explicit_cast);
    trace.scalar(e, to, 2);
    return result;
  }
  int cost = rank(e, to);
  // [dcl.init] Direct-initializing bool evaluates the nullptr_t operand
  // and produces false. Keep that evaluation even if the value is known.
  bool null_bool = direct && from->k == K::Null && to->k == K::Bool;
  // A named cast cannot fall through to the C-style reinterpretation
  // rules. The remaining pointer conversion is from suitably qualified
  // void* to a pointer to an object. Downcasts were adjusted above.
  if (named && cost >= 99 && !null_bool &&
      (from->ptr() || to->ptr() || from->k == K::Null || to->k == K::Null) &&
      !(pointer_pair && src->k == K::Void && dst->k != K::Fn &&
        includes_cv(dst, src)))
    diagnostic(loc,
               "invalid static_cast from '" + from->name + "' to '" + to->name +
                   "'",
               "E.cast.static");
  // [expr.cast, expr.type.conv] Once ordinary conversions are exhausted,
  // crossing between a pointer and a scalar needs a reinterpretation.
  // Use the named rules for representability and preserve the operation
  // for constant evaluation. Neither form can reinterpret to nullptr_t.
  if (mode == Conversion::Explicit && cost >= 99 && !null_bool) {
    if (pointer_pair) {
      // A C-style cast can combine a pointer reinterpretation with
      // removal of cv-qualifiers. Similar types and conversions through
      // void* can instead use const_cast or static_cast.
      bool through_void = (src->k == K::Void && dst->k != K::Fn) ||
                          (dst->k == K::Void && src->k != K::Fn);
      if (!through_void && !similar_types(from, to, false)) {
        trace.step("reinterpretation", "expr.reinterpret.cast");
        return ctx.make(N::Cast, loc, to->plain, {e}, "reinterpret");
      }
    } else if (from->ptr() || from->k == K::Null || to->ptr() ||
               to->k == K::Null) {
      trace.step("reinterpretation", "expr.reinterpret.cast");
      return named_cast(Token{Kind::Id, "reinterpret_cast", loc}, e, to);
    }
  }
  if (cost >= 99 && !null_bool &&
      !(explicit_cast && from->scalar() && to->scalar() && from->k != K::Info &&
        to->k != K::Info))
    diagnostic(loc, "cannot convert '" + from->name + "' to '" + to->name + "'",
               "E.type.conversion");
  trace.scalar(e, to, cost);
  if (from == to && !explicit_cast)
    return e;
  // [expr.const] A null void pointer still undergoes the conversion.
  // Preserve it until the evaluator knows which branch was taken.
  if (e->kind == N::Literal &&
      !(from->void_pointer() && to->ptr() && !to->void_pointer()) &&
      !ir::floating_effect(ir::Cast, from->ir_type(), to->ir_type())) {
    auto n = ir::evaluate(ir::Cast, from->ir_type(), to->ir_type(), e->bits);
    if (n) {
      if (trace)
        trace.row()["folded"] = true;
      // Folding must preserve type dependence, but the converted
      // value is no longer a written integer literal.
      auto folded = ctx.literal(loc, to->plain, *n);
      folded->type_dependence =
          fixed_argument(e) ? TypeDependence::Independent : e->type_dependence;
      return folded;
    }
  }
  return ctx.make(N::Cast, loc, to->plain, {e},
                  explicit_cast ? "explicit" : "implicit");
}
} // namespace cf::front
