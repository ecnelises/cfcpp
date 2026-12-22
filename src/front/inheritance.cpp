#include "front/parser.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
void Parser::baseClause(Record* r) {
    if (r->isUnion || r->complete || !r->bases.empty())
        diagnostic(r->loc, "invalid base clause", "E.class.base");
    do {
        auto loc = peek().loc;
        bool hidden = r->isClass;
        while (is("virtual") || is("public") || is("protected") || is("private")) {
            if (take("virtual"))
                diagnostic(loc, "virtual base subobjects are not supported",
                           "E.unsupported.virtual-base");
            hidden = !pop().is("public");
        }
        Spec spec;
        Ty t = specifiers(spec);
        if (!t->object() || t->incomplete() || t->record->isUnion)
            diagnostic(loc, "base must be a complete non-union class", "E.class.base");
        if (t->record->isFinal)
            diagnostic(loc, "cannot derive from final class '" + t->name + "'", "E.class.final");
        for (auto b : r->bases)
            if (b->type->plain == t->plain)
                diagnostic(loc, "duplicate direct base '" + t->name + "'", "E.class.base");
        auto base = ctx.variable(unqualified(t->name), t, loc, Storage::Field);
        base->isBase = true;
        base->hiddenBase = hidden;
        base->offset = int(alignUp(r->size, t->align()));
        if (int64_t(base->offset) + t->size() > INT_MAX / 2)
            diagnostic(loc, "class size exceeds implementation limit");
        r->size = base->offset + t->size();
        r->align = std::max(r->align, t->align());
        r->bases.push_back(base);
        r->fields.push_back(base);
    } while (take(","));
    if (!is("{")) error("expected a class definition after base clause");
}

// Nonnegative offsets identify a unique subobject. Distinguish ambiguity
// from absence, even when one of the paths is inaccessible.
int Record::offsetTo(const Record* target, bool publicOnly) const {
    if (target == this) return 0;
    int result = -1;
    bool hidden = false;
    for (auto b : bases) {
        int delta = b->type->record->offsetTo(target, publicOnly);
        if (delta == -1) continue;
        if (delta == -2 || result != -1) return -2;
        hidden = delta == -3 || (publicOnly && b->hiddenBase);
        result = hidden ? -3 : b->offset + delta;
    }
    return result;
}
namespace {
bool overrides(Function* f, Function* base) {
    if (f->dtor || base->dtor) return f->dtor && base->dtor;
    if (unqualified(f->name) != unqualified(base->name) || f->isConst != base->isConst ||
        f->refQualifier != base->refQualifier || f->params.size() != base->params.size() ||
        f->variadic != base->variadic)
        return false;
    for (size_t i = 0; i < f->params.size(); ++i)
        if (f->params[i]->type->plain != base->params[i]->type->plain) return false;
    return true;
}
} // namespace
void Record::layoutDispatch() {
    bool dynamic = std::ranges::any_of(methods, [](auto f) { return f->isVirtual; });
    for (auto base : bases) {
        auto r = base->type->record;
        dynamic |= r->polymorphic();
        virtualDestructor |= r->virtualDestructor;
    }
    if (dynamic && (bases.empty() || !bases.front()->type->record->polymorphic())) {
        // This record introduces its own primary dispatch pointer.
        align = std::max(8, align);
        for (auto field : fields)
            field->offset += align;
        size += align;
        tables.emplace_back();
    }
    for (auto base : bases)
        for (auto inherited : base->type->record->tables) {
            inherited.offset += base->offset;
            tables.push_back(std::move(inherited));
        }
    for (auto f : methods) {
        bool matched = false;
        for (auto& table : tables)
            for (size_t i = 0; i < table.slots.size(); ++i) {
                auto& slot = table.slots[i];
                auto parent = slot.target;
                if (parent->owner == this || !overrides(f, parent)) continue;
                if (parent->isFinal)
                    fail(f->loc, "cannot override final member '" + parent->name + "'",
                         "E.virtual.final");
                if (f->isStatic || parent->result != f->result ||
                    (parent->noThrow && !f->noThrow && !f->dtor))
                    fail(f->loc, "incompatible override of '" + parent->name + "'",
                         "E.virtual.signature");
                matched = true;
                f->isVirtual = true;
                if (!table.offset) f->vslot = int(i);
                slot = {f, -table.offset};
            }
        if (f->isOverride && !matched)
            fail(f->loc, "member '" + f->name + "' does not override a virtual function",
                 "E.virtual.override");
        if (!f->isVirtual && (f->isFinal || f->pure))
            fail(f->loc, "member must be virtual", "E.virtual.member");
        if (!f->isVirtual) continue;
        if (f->dtor) virtualDestructor = true;
        if (f->vslot < 0) {
            auto& slots = tables.front().slots;
            f->vslot = int(slots.size());
            slots.push_back({f, 0});
        }
    }
    for (auto& table : tables) {
        table.symbol = ".Lcf.vtable." + hexBytes(name) + "." + to_string(table.offset);
        for (auto& slot : table.slots)
            if (slot.target->pure && (!slot.target->dtor || slot.target->owner == this))
                abstract = true;
    }
}

Expr Parser::baseCast(Expr e, Ty target, int delta) {
    auto result = ctx.make(N::Cast, e->loc, target, {e}, "base");
    result->bits = uint64_t(delta);
    if (target->object()) {
        result->lvalue = e->lvalue;
        result->xvalue = !result->lvalue;
    }
    return result;
}
} // namespace cf::front
