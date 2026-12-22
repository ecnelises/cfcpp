#include "front/lower.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
string infoSymbol(Ty t) {
    return ".Lcf.type." + hexBytes(t->plain->name);
}
Expr Parser::typeIdExpression(Loc loc) {
    auto info = lookupType("::std::type_info");
    if (!info || !info->object() || info->incomplete())
        diagnostic(loc, "include <typeinfo> before using typeid", "E.typeid.header");
    need("(");
    Expr operand = nullptr;
    Ty type = enclosedType();
    if (!type) {
        ++unevaluated;
        operand = expression();
        --unevaluated;
        type = operand->type;
    }
    need(")");
    if (type && type->ref()) type = type->elem;
    if (!type || (type->object() && type->incomplete()))
        diagnostic(loc, "typeid requires a complete class type", "E.typeid.incomplete");
    type = type->plain;
    type->needsInfo = true;
    auto result = ctx.make(N::TypeId, loc, ty.qualify(info, true), {}, infoSymbol(type));
    if (operand && (operand->lvalue || operand->xvalue) && type->object() &&
        type->record->polymorphic())
        result->children.push_back(operand);
    if (!result->children.empty() && operand->kind == N::Deref) ctx.exceptions = true;
    result->lvalue = true;
    return result;
}

Expr Parser::dynamicCast(Expr e, Ty target, Loc loc) {
    bool ref = target->ref();
    if (!ref && !target->ptr())
        diagnostic(loc, "dynamic_cast destination must be a pointer or reference",
                   "E.cast.dynamic");
    if (!e->type || (!ref && !e->type->ptr()) || (target->k == K::Ref && !e->lvalue))
        diagnostic(loc, "invalid dynamic_cast operand", "E.cast.dynamic");
    Ty dest = target->elem, from = ref ? e->type : e->type->elem;
    bool toVoid = !ref && dest->k == K::Void;
    if (!from->object() || from->incomplete() ||
        (!toVoid && (!dest->object() || dest->incomplete())) || (from->isConst && !dest->isConst) ||
        (from->isVolatile && !dest->isVolatile))
        diagnostic(loc, "invalid type or cv-qualification in dynamic_cast", "E.cast.dynamic");
    if (!toVoid && from->record->offsetTo(dest->record, false) != -1) return convert(e, target);
    if (!from->record->polymorphic())
        diagnostic(loc, "dynamic_cast source is not polymorphic", "E.cast.polymorphic");
    auto result = ctx.make(N::Cast, loc, ref ? dest : target, {e}, "dynamic");
    if (!toVoid) {
        Quoted q;
        q.bytes = dest->plain->name;
        result->children.push_back(ctx.stringNode({Kind::String, "", loc}, q));
    }
    if (ref) ctx.exceptions = true;
    result->lvalue = target->k == K::Ref;
    result->xvalue = target->k == K::RRef;
    return result;
}

namespace {
// A descriptor starts with a type_info object and is followed by a list of
// unique public subobjects. Compare names by contents so separately compiled
// translation units do not depend on pointer identity or linker coalescing.
void emitFind(Context& ctx, ir::Module& module, bool eval) {
    Lower code(ctx, module, eval);
    auto& b = code.b;
    code.out.name = ".Lcf.rtti.find";
    code.out.local = true;
    code.out.constant = true;
    code.out.params = {ir::Ptr, ir::Ptr, ir::Ptr};
    code.out.result = ir::Ptr;
    int type = b.emit(ir::Arg, ir::Ptr, {}, 0);
    int top = b.emit(ir::Arg, ir::Ptr, {}, 1);
    int name = b.emit(ir::Arg, ir::Ptr, {}, 2);
    int slot = b.alloc(8, 8), position = b.alloc(8, 8);
    b.emit(ir::Store, ir::Void, {slot, code.offset(type, 16)});
    int test = b.label(), start = b.label(), compare = b.label(), match = b.label(),
        step = b.label();
    int next = b.label(), hit = b.label(), miss = b.label();
    b.jump(test);
    b.mark(test);
    int entry = b.emit(ir::Load, ir::Ptr, {slot});
    int key = b.emit(ir::Load, ir::Ptr, {entry});
    b.branch(code.cast(key, ir::Ptr, ir::Bool), start, miss);
    b.mark(start);
    b.emit(ir::Store, ir::Void, {position, b.literal(0, ir::I64)});
    b.jump(compare);
    b.mark(compare);
    int i = b.emit(ir::Load, ir::I64, {position});
    int ca = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {key, i})});
    int cb = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {name, i})});
    b.branch(b.emit(ir::Eq, ir::Bool, {ca, cb}), match, next);
    b.mark(match);
    b.branch(code.cast(ca, ir::U8, ir::Bool), step, hit);
    b.mark(step);
    b.emit(ir::Store, ir::Void, {position, b.emit(ir::Add, ir::I64, {i, b.literal(1, ir::I64)})});
    b.jump(compare);
    b.mark(next);
    b.emit(ir::Store, ir::Void, {slot, code.offset(entry, 16)});
    b.jump(test);
    b.mark(hit);
    int delta = b.emit(ir::Load, ir::I64, {code.offset(entry, 8)});
    b.emit(ir::Ret, ir::Void, {b.emit(ir::Add, ir::Ptr, {top, delta})});
    b.mark(miss);
    b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Ptr)});
}
} // namespace
void emitRTTI(Context& ctx, ir::Module& module, bool eval) {
    std::map<string, Ty> entries;
    for (auto& t : ctx.types.pool)
        if (t.needsInfo || (t.object() && t.record->complete && t.record->polymorphic()))
            entries.emplace(t.plain->name, t.plain);
    std::unordered_set<string> strings;
    auto nameOf = [&](Ty type) {
        auto name = ".Lcf.typename." + hexBytes(type->name);
        if (strings.insert(name).second)
            module.data.push_back({name, type->name + '\0', 1, true, true});
        return name;
    };
    for (auto& [name, t] : entries) {
        ir::Data d{infoSymbol(t), string(16, 0), 8, true, true};
        if (ctx.names.contains("std::type_info")) {
            auto info = ctx.names.at("std::type_info");
            if (info->object() && info->record->polymorphic())
                d.fixups.push_back({0, info->record->tables.front().symbol, 0});
        }
        d.fixups.push_back({8, nameOf(t), 0});
        auto add = [&](Ty base, int64_t delta) {
            int pos = int(d.bytes.size());
            d.fixups.push_back({pos, nameOf(base), 0});
            d.bytes.resize(pos + 16);
            for (int i = 0; i < 8; ++i)
                d.bytes[pos + 8 + i] = char(uint64_t(delta) >> (8 * i));
        };
        add(t, 0);
        if (t->object())
            for (auto& r : ctx.records) {
                if (&r == t->record || !r.complete) continue;
                int delta = t->record->offsetTo(&r);
                if (delta >= 0) add(r.type, delta);
            }
        d.bytes.resize(d.bytes.size() + 8);
        module.data.push_back(std::move(d));
    }
    if (std::ranges::any_of(ctx.nodes, [](auto& e) {
            return (e.kind == N::Cast && e.text == "dynamic" && e.children.size() > 1) ||
                   (e.kind == N::Handler && e.var);
        }))
        emitFind(ctx, module, eval);
}
int Lower::dynamicCast(Expr e) {
    bool ref = e->lvalue || e->xvalue;
    int pointer = ref ? place(e->arg()) : value(e->arg());
    int result = b.alloc(8, 8);
    b.emit(ir::Store, ir::Void, {result, b.literal(0, ir::Ptr)});
    int check = b.label(), done = b.label();
    b.branch(cast(pointer, ir::Ptr, ir::Bool), check, done);
    b.mark(check);
    int table = b.emit(ir::Load, ir::Ptr, {pointer});
    int delta = b.emit(ir::Load, ir::I64, {table});
    int top = b.emit(ir::Add, ir::Ptr, {pointer, delta});
    int adjusted = top;
    if (e->children.size() > 1) {
        int info = b.emit(ir::Load, ir::Ptr, {offset(table, 16)});
        adjusted = external(".Lcf.rtti.find", ir::Ptr, {info, top, place(e->arg(1))});
    }
    b.emit(ir::Store, ir::Void, {result, adjusted});
    b.jump(done);
    b.mark(done);
    int address = b.emit(ir::Load, ir::Ptr, {result});
    if (ref) {
        int success = b.label(), error = b.label();
        b.branch(cast(address, ir::Ptr, ir::Bool), success, error);
        b.mark(error);
        throwStandard("std::bad_cast", e->loc);
        b.mark(success);
    }
    return address;
}
} // namespace cf::front
