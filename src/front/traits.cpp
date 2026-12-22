#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
Ty scalarBase(Ty t) {
    while (t->array())
        t = t->elem;
    return t;
}
bool aggregate(Ty t) {
    if (t->array()) return true;
    if (!t->object() || t->record->lambda || t->record->polymorphic()) return false;
    for (auto base : t->record->bases)
        if (base->hiddenBase) return false;
    for (auto f : t->record->methods)
        if (f->ctor) return false;
    return true;
}
bool trivial(Ty t, bool copyOnly, bool destructionOnly = false) {
    if (t->array()) return trivial(t->elem, copyOnly, destructionOnly);
    if (!t->object()) return t->scalar() || t->ref();
    if (destructionOnly ? t->record->virtualDestructor : t->record->polymorphic()) return false;
    for (auto f : t->record->methods) {
        if (f->isDeleted) continue;
        if (f->dtor) return false;
        if (destructionOnly) continue;
        if (f->ctor || f->name.ends_with("::operator=")) {
            if (!copyOnly) return false;
            if (f->params.size() == 1 && f->params.front()->type->ref() &&
                f->params.front()->type->elem->plain == t->plain)
                return false;
        }
    }
    for (auto f : t->record->fields)
        if ((!copyOnly && !destructionOnly && f->init) ||
            !trivial(f->type, copyOnly, destructionOnly))
            return false;
    return true;
}
} // namespace
// Type transformations and compiler queries used by the library. The public
// names and overload sets live in the headers, not in the name resolver.
Ty Parser::transform() {
    auto loc = need("__builtin_cfcpp_type").loc;
    need("(");
    auto op = identifier().text;
    need(",");
    if (op == "conditional" || op == "enable_if") {
        bool choose = constant(ctx, boolean(expression(2)));
        need(",");
        Ty a = typeId(), b = nullptr;
        if (take(",")) b = typeId();
        need(")");
        if (!(choose ? a : b))
            diagnostic(loc, "disabled type in substitution", "E.template.disabled");
        return choose ? a : b;
    }
    Ty t = typeId(), u = nullptr;
    if (take(",")) u = typeId();
    need(")");
    if (op == "remove_reference") return t->ref() ? t->elem : t;
    if (op == "remove_const") return ty.qualify(t->plain, false, t->isVolatile);
    if (op == "remove_volatile") return ty.qualify(t->plain, t->isConst);
    if (op == "remove_cv") return t->plain;
    if (op == "remove_cvref") return (t->ref() ? t->elem : t)->plain;
    if (op == "add_const") return ty.qualify(t, true);
    if (op == "add_volatile") return ty.qualify(t, false, true);
    if (op == "add_cv") return ty.qualify(t, true, true);
    if (op == "remove_pointer") return t->ptr() ? t->elem : t;
    if (op == "add_pointer") return ty.ptr(t->ref() ? t->elem : t);
    if (op == "add_lvalue_reference" || op == "add_rvalue_reference")
        return t->k == K::Void ? t : ty.ref(t, op == "add_rvalue_reference");
    if (op == "remove_extent") return t->array() ? t->elem : t;
    if (op == "remove_all_extents") return scalarBase(t);
    if (op == "decay") return ty.decay(t);
    if (op == "underlying_type" && t->k == K::Enum) return t->elem;
    if (op == "type_identity") return t;
    if (op == "make_signed" || op == "make_unsigned") {
        if (!(t->integral() || t->k == K::Enum) || t->k == K::Bool)
            diagnostic(loc, "sign transformation requires a non-bool integer or enum");
        Ty base = t;
        if (t->k == K::Char8 || t->k == K::Char16 || t->k == K::Char32 || t->k == K::WChar ||
            t->k == K::Enum)
            base = ty[t->size() == 1              ? K::SChar
                      : t->size() == 2            ? K::Short
                      : t->size() == 4            ? K::Int
                      : ty.target.longSize() == 8 ? K::Long
                                                  : K::LLong];
        auto unsign = ty.unsignedOf(base);
        auto result = op == "make_unsigned" ? unsign : ty[static_cast<K>(int(unsign->k) - 1)];
        return ty.qualify(result, t->isConst, t->isVolatile);
    }
    if (op == "common_type" && u) {
        t = ty.decay(t);
        u = ty.decay(u);
        if (t == u) return t;
        if (t->number() && u->number()) return ty.common(t, u);
        if (t->ptr() && u->k == K::Null) return t;
        if (u->ptr() && t->k == K::Null) return u;
        if (t->ptr() && u->ptr() && t->elem->plain == u->elem->plain)
            return ty.ptr(ty.qualify(t->elem, u->elem->isConst, u->elem->isVolatile));
    }
    diagnostic(loc, "unavailable type transformation '" + op + "' for '" + t->name + "'",
               "E.trait");
}
Expr Parser::trait() {
    auto loc = need("__builtin_cfcpp_trait").loc;
    need("(");
    auto op = identifier().text;
    need(",");
    Ty t = typeId();
    if (op == "extent" || op == "rank" || op == "alignment_of") {
        uint64_t result = 0;
        if (op == "extent") {
            auto depth = take(",") ? constant(ctx, expression(2)) : 0;
            while (t->array() && depth) {
                t = t->elem;
                --depth;
            }
            if (t->array()) result = t->count;
        } else if (op == "rank") {
            while (t->array()) {
                t = t->elem;
                ++result;
            }
        } else
            result = t->align();
        need(")");
        return ctx.literal(loc, ty.sizeType(), result);
    }
    Types rest;
    while (take(","))
        rest.push_back(typeId());
    need(")");
    auto other = [&]() {
        if (rest.size() != 1) diagnostic(loc, "trait '" + op + "' requires two types", "E.trait");
        return rest.front();
    };
    auto arg = [&](Ty u) {
        auto n = ctx.make(N::Unresolved, loc, u->ref() ? u->elem : u);
        n->lvalue = u->k == K::Ref;
        n->xvalue = u->k == K::RRef;
        return n;
    };
    auto test = [&]() -> bool {
        if (op == "is_same") return t == other();
        if (op == "is_void") return t->k == K::Void;
        if (op == "is_null_pointer") return t->k == K::Null;
        if (op == "is_integral") return t->integral();
        if (op == "is_floating_point") return t->real();
        if (op == "is_array") return t->array();
        if (op == "is_enum") return t->k == K::Enum;
        if (op == "is_scoped_enum") return t->k == K::Enum && t->scoped;
        if (op == "is_union") return t->object() && t->record->isUnion;
        if (op == "is_class") return t->object() && !t->record->isUnion;
        if (op == "is_function") return t->k == K::Fn;
        if (op == "is_pointer") return t->ptr();
        if (op == "is_lvalue_reference") return t->k == K::Ref;
        if (op == "is_rvalue_reference") return t->k == K::RRef;
        if (op == "is_reference") return t->ref();
        if (op == "is_arithmetic") return t->integral() || t->real();
        if (op == "is_fundamental")
            return t->integral() || t->real() || t->k == K::Void || t->k == K::Null;
        if (op == "is_object") return !t->ref() && t->k != K::Void && t->k != K::Fn;
        if (op == "is_scalar") return t->scalar();
        if (op == "is_compound")
            return !(t->integral() || t->real() || t->k == K::Void || t->k == K::Null);
        if (op == "is_const") return scalarBase(t)->isConst;
        if (op == "is_volatile") return scalarBase(t)->isVolatile;
        if (op == "is_trivial") return !t->ref() && trivial(t, false);
        if (op == "is_trivially_copyable") return !t->ref() && trivial(t, true);
        if (op == "is_trivially_destructible") return !t->incomplete() && trivial(t, true, true);
        if (op == "is_polymorphic") return t->object() && t->record->polymorphic();
        if (op == "is_abstract") return t->object() && t->record->abstract;
        if (op == "is_final") return t->object() && t->record->isFinal;
        if (op == "has_virtual_destructor") return t->object() && t->record->virtualDestructor;
        if (op == "is_empty")
            return t->object() && !t->record->isUnion && !t->record->polymorphic() &&
                   t->record->fields.empty();
        if (op == "is_aggregate") return aggregate(t);
        if (op == "is_signed") return t->real() || (t->integral() && ir::sign(t->irType()));
        if (op == "is_unsigned") return t->integral() && !ir::sign(t->irType());
        if (op == "is_bounded_array") return t->array() && t->count != 0;
        if (op == "is_unbounded_array") return t->array() && t->count == 0;
        if (op == "is_base_of") {
            auto u = other();
            return t->object() && !t->record->isUnion && u->object() &&
                   u->record->offsetTo(t->record, false) != -1;
        }
        if (op == "is_convertible") {
            auto dest = other();
            if (t->k == K::Void || dest->k == K::Void) return t->k == dest->k;
            return !(dest->array() || dest->k == K::Fn) && rank(arg(t), dest) < 99;
        }
        if (op == "is_destructible") {
            if (t->ref()) return true;
            auto object = scalarBase(t);
            if (t->incomplete()) return false;
            if (object->object())
                for (auto f : object->record->methods)
                    if (f->dtor && f->isDeleted) return false;
            return true;
        }
        if (op == "is_constructible" || op == "is_trivially_constructible") {
            if (t->incomplete()) return false;
            if (op == "is_trivially_constructible" && !trivial(t, !rest.empty())) return false;
            if (!t->object())
                return rest.empty() ? !t->ref() : rest.size() == 1 && rank(arg(rest[0]), t) < 99;
            bool seen = false;
            for (auto f : t->record->methods) {
                if (!f->ctor) continue;
                seen = true;
                if (f->isDeleted || f->params.size() < rest.size()) continue;
                if (f->params.size() > rest.size() && !f->params[rest.size()]->init) continue;
                bool ok = true;
                for (size_t i = 0; i < rest.size(); ++i)
                    if (rank(arg(rest[i]), f->params[i]->type) >= 99) ok = false;
                if (ok) return true;
            }
            if (rest.size() == 1 && arg(rest[0])->type->plain == t->plain) {
                for (auto f : t->record->methods)
                    if (f->ctor && f->params.size() == 1 && f->params[0]->type->ref() &&
                        f->params[0]->type->elem->plain == t->plain && f->isDeleted)
                        return false;
                return true;
            }
            if (seen || rest.size() > t->record->fields.size()) return false;
            for (size_t i = 0; i < rest.size(); ++i)
                if (rank(arg(rest[i]), t->record->fields[i]->type) >= 99) return false;
            return true;
        }
        if (op == "is_assignable") {
            auto source = other();
            return t->k == K::Ref && !t->elem->isConst && !t->elem->array() &&
                   rank(arg(source), t->elem) < 99;
        }
        diagnostic(loc, "unknown type query '" + op + "'", "E.trait");
    };
    return literal(loc, test(), K::Bool);
}
} // namespace cf::front
