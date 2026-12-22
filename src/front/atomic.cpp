#include "front/lower.hpp"
#include "front/parser.hpp"

namespace cf::front {
Expr Parser::bitCast(Loc loc) {
    need("(");
    Ty type = typeId();
    need(",");
    auto operand = expression(2);
    need(")");
    auto valid = [](Ty t) {
        if (!t || t->incomplete() || t->ref()) return false;
        return t->aggregate() || (t->scalar() && t->size() == ir::size(t->irType()));
    };
    Ty from = operand->type;
    if (!valid(type) || !valid(from) || type->array() || type->size() != from->size())
        diagnostic(loc, "bit_cast requires equal-size complete objects", "E.bit_cast");
    auto permitted = [](auto&& self, Ty t) -> bool {
        if (t->isVolatile || t->ptr() || t->ref() || t->k == K::Null) return false;
        if (t->array()) return self(self, t->elem);
        if (t->object()) {
            if (t->record->isUnion) return false;
            for (auto member : t->record->fields)
                if (!self(self, member->type)) return false;
        }
        return true;
    };
    auto result = ctx.make(N::BitCast, loc, type, {operand});
    // Aggregate and pointer representations go through storage, preserving
    // shadow initialization and pointer provenance in the checked machine.
    if (type->aggregate() || from->aggregate() || type->irType() == ir::Ptr ||
        from->irType() == ir::Ptr)
        result->bits = 1;
    if (!permitted(permitted, type) || !permitted(permitted, from)) {
        result->text = "runtime";
        result->bits = 1;
    }
    return result;
}
Expr Parser::atomicExpression(Loc loc) {
    need("(");
    auto op = identifier().text;
    if (op == "fence") {
        need(")");
        return ctx.make(N::Atomic, loc, ty[K::Void], {}, op);
    }
    if (op != "load" && op != "store" && op != "exchange" && op != "compare")
        diagnostic(loc, "unsupported atomic operation", "E.atomic");
    need(",");
    auto pointer = decay(expression(2));
    if (!pointer->type->ptr()) diagnostic(loc, "atomic operation requires an address", "E.atomic");
    auto value = pointer->type->elem;
    auto raw = value->plain;
    if (!raw->scalar() || raw->size() != ir::size(raw->irType()) ||
        (value->isConst && op != "load"))
        diagnostic(loc, "invalid atomic object type '" + value->name + "'", "E.atomic");
    Args args{pointer};
    if (op == "compare") {
        need(",");
        args.push_back(convert(expression(2), ty.ptr(raw)));
    }
    if (op != "load") {
        need(",");
        args.push_back(convert(expression(2), raw));
    }
    need(")");
    return ctx.make(N::Atomic, loc,
                    op == "store"     ? ty[K::Void]
                    : op == "compare" ? ty[K::Bool]
                                      : raw,
                    std::move(args), op);
}
int Lower::atomicExpression(Expr e) {
    if (e->text == "fence") return b.emit(ir::AtomicFence);
    Ty type = e->arg()->type->elem->plain;
    auto t = type->irType();
    int pointer = value(e->arg());
    if (e->text == "load") return b.emit(ir::AtomicLoad, t, {pointer});
    if (e->text == "store") return b.emit(ir::AtomicStore, ir::Void, {pointer, value(e->arg(1))});
    if (e->text == "exchange") return b.emit(ir::AtomicExchange, t, {pointer, value(e->arg(1))});
    int expected = value(e->arg(1)), desired = value(e->arg(2));
    int before = b.emit(ir::Load, t, {expected});
    b.loc = e->loc;
    int actual = b.emit(ir::AtomicCompare, t, {pointer, before, desired});
    // Compare value representations. IEEE zero signs and NaN payloads matter.
    auto bits = [&](int v) {
        if (!ir::floating(t)) return v;
        return b.emit(ir::BitCast, t == ir::F32 ? ir::U32 : ir::U64, {v});
    };
    int same = b.emit(ir::Eq, ir::Bool, {bits(actual), bits(before)});
    int update = b.label(), done = b.label();
    b.branch(same, done, update);
    b.mark(update);
    b.emit(ir::Store, ir::Void, {expected, actual});
    b.jump(done);
    b.mark(done);
    return same;
}
} // namespace cf::front
