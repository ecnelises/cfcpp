#include "front/parser.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
bool nullConstant(Expr e) {
    return e->type && (e->type->k == K::Null ||
                       (e->kind == N::Literal && e->type->integral() && e->bits == 0));
}
bool compatiblePtr(Ty a, Ty b) {
    return a->ptr() && b->ptr() && (a->elem->plain == b->elem->plain || b->elem->k == K::Void) &&
           (!a->elem->isConst || b->elem->isConst) && (!a->elem->isVolatile || b->elem->isVolatile);
}
bool invalidEnumConversion(Ty a, Ty b) {
    if (b->k == K::Enum) std::swap(a, b);
    return a->k == K::Enum && (b->real() || (b->k == K::Enum && a->plain != b->plain));
}
bool arithmetic(string_view s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}
bool comparison(string_view s) {
    return s == "==" || s == "!=" || s == "<" || s == ">" || s == "<=" || s == ">=";
}
} // namespace
Expr Parser::decay(Expr e) {
    if (e->kind == N::Function && !unevaluated) requireBody(e->fn, e->loc);
    if (!e->type) diagnostic(e->loc, "expression has no deduced type");
    if (e->type->array() || e->type->k == K::Fn)
        return ctx.make(N::Address, e->loc, ty.decay(e->type), {e}, "decay");
    return e;
}
Expr Parser::address(Expr e, Loc loc) {
    if (e->kind == N::Function && !unevaluated) requireBody(e->fn, loc);
    if (!e->lvalue && e->kind != N::Function && !e->xvalue)
        diagnostic(loc, "address-of requires an lvalue");
    return ctx.make(N::Address, loc, ty.ptr(e->type), {e}, "&");
}
Expr Parser::deref(Expr e, Loc loc) {
    e = decay(e);
    if (!e->type->ptr() || e->type->elem->k == K::Void)
        diagnostic(loc, "indirection requires a pointer to an object or function");
    auto result = ctx.make(N::Deref, loc, e->type->elem, {e}, "*");
    result->lvalue = true;
    return result;
}
int Parser::rank(Expr e, Ty to) const {
    if (!e->type) return e->kind == N::Init ? 2 : 99;
    Ty from = e->type;
    if (to->ref()) {
        auto t = to->elem;
        if (to->k == K::RRef && e->lvalue) return 99;
        if (to->k == K::Ref && !t->isConst && !e->lvalue) return 99;
        if (from->isConst && !t->isConst) return 99;
        if (from->plain == t->plain) return from == t ? 0 : 1;
        if (from->object() && t->object() &&
            from->record->offsetTo(t->record, owner != from->record) >= 0)
            return 2;
        if (!t->isConst) return 99;
        to = t;
    }
    if (from->plain == to->plain) return 0;
    from = ty.decay(from);
    if (from->plain == to->plain) return 0;
    if (to->k == K::Bool && (from->ptr() || from->k == K::Null)) return 3;
    if (to->ptr() && nullConstant(e)) return 2;
    if (to->ptr() && to->elem->k == K::Fn && from->object() && from->record->captureless) {
        if (ctx.generic.contains(from->record->name + "::operator()")) return 4;
        for (auto f : from->record->methods)
            if (f->type(ty) == to->elem) return 4;
        return 99;
    }
    if (to->object() && from->object() &&
        from->record->offsetTo(to->record, owner != from->record) >= 0)
        return 2;
    if (from->ptr() && to->ptr() && from->elem->object() && to->elem->object() &&
        (!from->elem->isConst || to->elem->isConst) &&
        (!from->elem->isVolatile || to->elem->isVolatile) &&
        from->elem->record->offsetTo(to->elem->record, owner != from->elem->record) >= 0)
        return 2;
    if (compatiblePtr(from, to)) return to->elem->k == K::Void ? 2 : 1;
    if (from->number() && to->number() && to->k != K::Enum) {
        if (ty.promote(from) == to->plain || (from->k == K::Float && to->k == K::Double)) return 1;
        return 2;
    }
    if (to->object()) {
        for (auto f : to->record->methods) {
            if (!f->ctor || f->params.empty() || (f->params.size() > 1 && !f->params[1]->init))
                continue;
            auto arg = f->params[0]->type;
            auto dest = arg->ref() ? arg->elem : arg;
            if (dest->object()) continue;
            if (rank(e, arg) < 99) return 4;
        }
    }
    return 99;
}
Expr Parser::convert(Expr e, Ty to, bool explicitCast) {
    Depth guard(*this);
    if (!e || !to) error("missing operand or type");
    if (e->kind == N::Init && !e->type) return initialize(to, e, true);
    if (!e->type) diagnostic(e->loc, "cannot convert an unresolved expression");
    auto loc = e->loc;
    if (to->k == K::Void && explicitCast) return ctx.make(N::Cast, loc, to, {e});
    if (to->ref()) {
        Ty t = to->elem;
        if (rank(e, to) >= 99 && !explicitCast)
            diagnostic(loc, "cannot bind '" + to->name + "' to '" + e->type->name + "'",
                       "E.type.reference");
        if (e->type->plain != t->plain) e = convert(e, t, explicitCast);
        if (!e->lvalue && !e->xvalue) {
            e = ctx.make(N::Construct, loc, t, {e}, "temporary");
            e->xvalue = true;
        }
        if (explicitCast) {
            auto n = ctx.make(N::Cast, loc, t, {e}, "reference");
            n->lvalue = to->k == K::Ref;
            n->xvalue = !n->lvalue;
            return n;
        }
        return e;
    }
    e = decay(e);
    Ty from = e->type;
    bool pointerPair = to->ptr() && from->ptr();
    Ty src = pointerPair ? from->elem : from;
    Ty dst = pointerPair ? to->elem : to;
    if (src->object() && dst->object() && src->plain != dst->plain) {
        int delta = src->record->offsetTo(dst->record, owner != src->record);
        if (delta >= 0 && (!pointerPair || !src->isConst || dst->isConst))
            return baseCast(e, to, delta);
        if (explicitCast) {
            int down = dst->record->offsetTo(src->record, owner != dst->record);
            if (down >= 0) return baseCast(e, to, -down);
        }
        if (delta < -1)
            diagnostic(loc, "ambiguous or inaccessible base '" + dst->name + "'",
                       "E.class.conversion");
    }
    if (to->object()) {
        if (from->plain == to->plain) return e;
        return construct(to, {e}, loc);
    }
    if (from->object()) {
        if (from->record->captureless && to->ptr() && to->elem->k == K::Fn)
            return lambdaPointer(e, to);
        auto methods = candidates(from->plain->name + "::operator " + to->name);
        if (!methods.empty()) return invoke(resolve(methods, {}, e, loc, "conversion"), {}, e, loc);
    }
    if (rank(e, to) >= 99 && !(explicitCast && from->scalar() && to->scalar() &&
                               !((from->real() && to->ptr()) || (from->ptr() && to->real()))))
        diagnostic(loc, "cannot convert '" + from->name + "' to '" + to->name + "'",
                   "E.type.conversion");
    if (from == to && !explicitCast) return e;
    if (e->kind == N::Literal) {
        auto n = ir::evaluate(ir::Cast, from->irType(), to->irType(), e->bits);
        if (n) return ctx.literal(loc, to->plain, *n);
    }
    return ctx.make(N::Cast, loc, to->plain, {e}, explicitCast ? "explicit" : "implicit");
}
void Parser::modifiable(Expr value, Loc loc) {
    if (!value->type || !value->lvalue || value->type->array() || value->type->isConst ||
        value->type->k == K::Fn)
        diagnostic(loc, "expression is not a modifiable lvalue", "E.type.modify");
}
Expr Parser::unary(string op, Expr e, Loc loc, bool post) {
    if (!e->type) diagnostic(loc, "unresolved unary operand");
    if (e->type->object()) {
        Args args;
        if (post) args.push_back(literal(loc, 0));
        auto methods = functions(e->type->plain->name + "::operator" + op, args, loc);
        if (!methods.empty()) return invoke(resolve(methods, args, e, loc, op), args, e, loc);
    }
    if (op == "+" && e->type->object() && e->type->record->captureless &&
        !ctx.generic.contains(e->type->record->name + "::operator()") &&
        e->type->record->methods.size() == 1)
        return lambdaPointer(e, ty.ptr(e->type->record->methods.front()->type(ty)));
    if (op == "&") return address(e, loc);
    if (op == "*") return deref(e, loc);
    if (op == "++" || op == "--") {
        modifiable(e, loc);
        if ((!e->type->number() && !e->type->ptr()) || e->type->k == K::Bool ||
            (e->type->ptr() && e->type->elem->incomplete()))
            diagnostic(loc, "invalid increment or decrement");
        auto n = ctx.make(N::Update, loc, e->type, {e}, op);
        n->bits = post;
        n->lvalue = !post;
        return n;
    }
    e = decay(e);
    if (op == "!") return ctx.make(N::Unary, loc, ty[K::Bool], {boolean(e)}, op);
    if (op == "+" && e->type->ptr()) return e;
    if (!e->type->number() || (op == "~" && e->type->real()))
        diagnostic(loc, "invalid operand to '" + op + "'");
    auto t = ty.promote(e->type);
    return ctx.make(N::Unary, loc, t, {convert(e, t)}, op);
}
Expr Parser::binary(string op, Expr a, Expr b, Loc loc) {
    if (!a->type || !b->type) diagnostic(loc, "unresolved operand to '" + op + "'");
    if (a->type->object() || b->type->object() || a->type->k == K::Enum || b->type->k == K::Enum) {
        string name = "operator" + op;
        if (a->type->object()) {
            auto methods = functions(a->type->plain->name + "::" + name, {b}, loc);
            std::erase_if(methods, [&](Function* f) {
                return f->params.size() != 1 || rank(b, f->params[0]->type) >= 99 ||
                       (a->type->isConst && !f->isConst);
            });
            if (!methods.empty()) return invoke(resolve(methods, {b}, a, loc, name), {b}, a, loc);
        }
        auto set = functions(name, {a, b}, loc);
        if (set.empty()) {
            for (auto t : {a->type, b->type})
                if ((t->object() || t->k == K::Enum) && !scopeOf(t->plain->name).empty()) {
                    set = functions(scopeOf(t->plain->name) + "::" + name, {a, b}, loc);
                    if (!set.empty()) break;
                }
        }
        std::erase_if(set, [&](Function* f) {
            return f->method() || f->params.size() != 2 || rank(a, f->params[0]->type) >= 99 ||
                   rank(b, f->params[1]->type) >= 99;
        });
        if (!set.empty())
            return invoke(resolve(set, {a, b}, nullptr, loc, name), {a, b}, nullptr, loc);
    }
    if (op == ",") {
        auto e = ctx.make(N::Binary, loc, b->type, {a, b}, op);
        e->lvalue = b->lvalue;
        e->xvalue = b->xvalue;
        return e;
    }
    if (op == "&&" || op == "||")
        return ctx.make(N::Binary, loc, ty[K::Bool], {boolean(a), boolean(b)}, op);
    a = decay(a);
    b = decay(b);
    if (op == "+" && b->type->ptr() && a->type->integral()) std::swap(a, b);
    Ty x = a->type, y = b->type;
    if ((op == "+" || op == "-") && x->ptr() && !x->elem->incomplete()) {
        if (y->integral())
            return ctx.make(N::Binary, loc, x->plain, {a, convert(b, ty.diffType())}, op);
        if (op == "-" && y->ptr() && x->elem->plain == y->elem->plain)
            return ctx.make(N::Binary, loc, ty.diffType(), {a, b}, op);
    }
    if (comparison(op) && (x->ptr() || y->ptr() || x->k == K::Null || y->k == K::Null)) {
        if (x->k == K::Null && y->k == K::Null) return literal(loc, op == "==", K::Bool);
        if (x->ptr() && (compatiblePtr(y, x) || nullConstant(b)))
            b = convert(b, x);
        else if (y->ptr() && (compatiblePtr(x, y) || nullConstant(a)))
            a = convert(a, y);
        else
            diagnostic(loc, "comparison between incompatible pointer types");
        return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
    }
    if (comparison(op) && x->k == K::Enum && x->plain == y->plain)
        return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
    if (!x->number() || !y->number() ||
        ((x->real() || y->real()) && !arithmetic(op) && !comparison(op)))
        diagnostic(loc, "invalid operands '" + x->name + "' and '" + y->name + "' to '" + op + "'",
                   "E.type.binary");
    if (op != "<<" && op != ">>" && ctx.opt.dialect.year >= 26 && invalidEnumConversion(x, y))
        diagnostic(loc, "invalid enumeration operands to usual arithmetic conversions in C++26",
                   "E.type.enum.arithmetic");
    auto t = op == "<<" || op == ">>" ? ty.promote(x) : ty.common(x, y);
    return ctx.make(N::Binary, loc, comparison(op) ? ty[K::Bool] : t,
                    {convert(a, t), convert(b, t)}, op);
}
Expr Parser::assign(string op, Expr a, Expr b, Loc loc) {
    if (a->type && a->type->object()) {
        auto methods = functions(a->type->plain->name + "::operator" + op, {b}, loc);
        if (!methods.empty()) return invoke(resolve(methods, {b}, a, loc, op), {b}, a, loc);
    }
    modifiable(a, loc);
    if (op != "=") b = binary(op.substr(0, op.size() - 1), a, b, loc);
    auto e = ctx.make(N::Assign, loc, a->type, {a, convert(b, a->type)}, op);
    e->lvalue = true;
    return e;
}
Expr Parser::conditional(Expr cond, Expr yes, Expr no, Loc loc) {
    if (!yes->type || !no->type) diagnostic(loc, "untyped operand to conditional");
    if (yes->kind == N::Throw || no->kind == N::Throw) {
        auto other = yes->kind == N::Throw ? no : yes;
        auto result = ctx.make(N::Conditional, loc, other->type, {boolean(cond), yes, no});
        result->lvalue = other->lvalue;
        result->xvalue = other->xvalue;
        return result;
    }
    Ty t = yes->type;
    bool lvalue = yes->lvalue && no->lvalue && t->plain == no->type->plain;
    bool xvalue = yes->xvalue && no->xvalue && t->plain == no->type->plain;
    if (lvalue || xvalue) {
        t = ty.qualify(t, no->type->isConst, no->type->isVolatile);
    } else {
        yes = decay(yes);
        no = decay(no);
        t = yes->type;
        auto u = no->type;
        if (t->plain == u->plain)
            t = t->object() ? t : t->plain;
        else if (t->number() && u->number()) {
            if (ctx.opt.dialect.year >= 26 && invalidEnumConversion(t, u))
                diagnostic(loc, "invalid enumeration operands to conditional in C++26",
                           "E.type.enum.arithmetic");
            t = ty.common(t, u);
        } else if (t->ptr() && u->ptr() &&
                   (t->elem->plain == u->elem->plain || t->elem->k == K::Void ||
                    u->elem->k == K::Void)) {
            auto element = t->elem->k == K::Void ? t->elem : u->elem;
            t = ty.ptr(ty.qualify(element, t->elem->isConst || u->elem->isConst,
                                  t->elem->isVolatile || u->elem->isVolatile));
        } else if (u->ptr() && nullConstant(yes))
            t = u;
        else if (t->plain != u->plain && !(t->ptr() && nullConstant(no)))
            diagnostic(loc, "incompatible conditional operands");
        if (t->k != K::Void) {
            yes = convert(yes, t);
            no = convert(no, t);
        }
    }
    auto e = ctx.make(N::Conditional, loc, t, {boolean(cond), yes, no});
    e->lvalue = lvalue;
    e->xvalue = xvalue;
    return e;
}
} // namespace cf::front
