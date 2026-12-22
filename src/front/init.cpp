#include "front/parser.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
Expr Parser::initialize(Ty type, Expr value, bool listInit) {
    Depth guard(*this);
    if (!value) return nullptr;
    auto loc = value->loc;
    if (value->kind == N::Init && !value->type) {
        auto& args = value->children;
        if (type->ref()) {
            if (args.size() == 1) return convert(args.front(), type);
            return convert(initialize(type->elem, value, true), type);
        }
        if (type->object()) {
            auto& r = *type->record;
            if (!r.complete) diagnostic(loc, "initializer for incomplete class '" + r.name + "'");
            if (!candidates(r.name + "::" + unqualified(r.name)).empty())
                return construct(type, args, loc);
            if (args.size() == 1 && args[0]->type && args[0]->type->plain == type->plain)
                return args[0];
            size_t max = r.isUnion ? std::min<size_t>(r.fields.size(), 1) : r.fields.size();
            if (args.size() > max)
                diagnostic(loc, "too many initializers for '" + type->name + "'");
            Args members;
            for (size_t i = 0; i < max; ++i) {
                auto f = r.fields[i];
                Expr init = i < args.size() ? args[i] : f->init;
                if (!init && f->type->ref())
                    diagnostic(loc, "missing initializer for reference member '" + f->name + "'");
                if (!init) init = ctx.make(N::Init, loc);
                members.push_back(initialize(f->type, init, listInit));
            }
            return ctx.make(N::Init, loc, type, std::move(members));
        }
        if (type->array()) {
            if (args.size() == 1 && args.front()->kind == N::String)
                return initialize(type, args.front(), true);
            if (args.size() > size_t(type->count)) diagnostic(loc, "too many array elements");
            Args elements;
            for (auto arg : args)
                elements.push_back(initialize(type->elem, arg, listInit));
            return ctx.make(N::Init, loc, type, std::move(elements));
        }
        if (args.empty()) return ctx.literal(loc, type, 0);
        if (args.size() != 1) diagnostic(loc, "excess elements in scalar initializer");
        return initialize(type, args.front(), listInit);
    }
    if (type->array()) {
        if (value->kind != N::String || value->type->elem->plain != type->elem->plain)
            diagnostic(loc, "array initialization requires a braced list or string");
        if (value->type->count > type->count)
            diagnostic(loc, "string is too long for the destination array");
        return value;
    }
    if (listInit && value->type && value->type->number() && type->number()) {
        auto from = value->type;
        bool narrowing = false;
        if (from->real() && !type->real())
            narrowing = true;
        else if ((from->integral() && type->real()) ||
                 (from->real() && type->real() && from->rank() > type->rank()) ||
                 (from->integral() && type->integral() &&
                  (from->size() > type->size() ||
                   (ir::sign(from->irType()) != ir::sign(type->irType()) &&
                    (ir::sign(from->irType()) || from->size() >= type->size())) ||
                   type->k == K::Bool))) {
            auto c = tryConstant(ctx, value);
            narrowing = true;
            if (c) {
                auto v = ir::evaluate(ir::Cast, from->irType(), type->irType(), c->bits);
                if (v) {
                    auto back = ir::evaluate(ir::Cast, type->irType(), from->irType(), *v);
                    narrowing = !back || *back != c->bits;
                    if (from->integral() && type->integral() &&
                        ir::sign(from->irType()) != ir::sign(type->irType()) &&
                        (ir::sign(from->irType()) ? int64_t(c->bits) < 0 : int64_t(*v) < 0))
                        narrowing = true;
                }
            }
        }
        if (narrowing)
            diagnostic(loc,
                       "narrowing conversion from '" + from->name + "' to '" + type->name + "'",
                       "E.init.narrowing");
    }
    if (listInit && type->k == K::Bool && value->type && value->type->ptr())
        diagnostic(loc, "narrowing pointer conversion");
    return convert(value, type);
}
Expr Parser::initializer(Ty type, bool direct) {
    auto loc = peek().loc;
    if (is("{")) return initialize(type, braced(), true);
    if (direct && take("(")) {
        auto args = list(")");
        if (type->object()) return construct(type, std::move(args), loc);
        return initialize(type, ctx.make(N::Init, loc, nullptr, std::move(args)), false);
    }
    return initialize(type, expression(2));
}
} // namespace cf::front
