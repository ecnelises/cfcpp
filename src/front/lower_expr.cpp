#include "front/lower.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
ir::Op operation(const string& op) {
    static const Map<ir::Op> codes = {
        {"+", ir::Add},  {"-", ir::Sub},    {"*", ir::Mul},   {"/", ir::Div},
        {"%", ir::Mod},  {"&", ir::BitAnd}, {"|", ir::BitOr}, {"^", ir::BitXor},
        {"<<", ir::Shl}, {">>", ir::Shr},   {"==", ir::Eq},   {"!=", ir::Ne},
        {"<", ir::Lt},   {"<=", ir::Le},    {">", ir::Gt},    {">=", ir::Ge}};
    if (!codes.contains(op)) fail("unsupported binary operation '" + op + "'");
    return codes.at(op);
}
int Lower::load(int p, Ty t) {
    if (t->aggregate() || t->k == K::Fn) return p;
    int id = b.emit(ir::Load, t->irType(), {p});
    out.code.back().vol = t->isVolatile;
    return id;
}
void Lower::store(int p, int v, Ty t) {
    if (t->aggregate()) {
        b.emit(ir::Copy, ir::Void, {p, v}, t->size());
        return;
    }
    b.emit(ir::Store, ir::Void, {p, v});
    out.code.back().vol = t->isVolatile;
}
int Lower::cast(int v, ir::Type from, ir::Type to) {
    if (from == to) return v;
    if (to == ir::Void) return 0;
    return b.emit(ir::Cast, to, {v});
}
int Lower::offset(int p, int64_t n) {
    if (!n) return p;
    return b.emit(ir::Add, ir::Ptr, {p, b.literal(n, ir::I64)});
}
int Lower::allocate(Ty type) {
    if (type->incomplete() || type->size() <= 0)
        fail(b.loc, "cannot allocate '" + type->name + "'", "E.lower");
    return b.alloc(type->size(), type->align());
}
int Lower::variable(Variable* v) {
    if (v->binding) return place(v->binding);
    if (auto it = locals.find(v); it != locals.end()) return it->second;
    if (v->storage == Storage::Global) {
        int p = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v->symbol);
        if (v->type->ref()) p = b.emit(ir::Load, ir::Ptr, {p});
        return p;
    }
    if (eval && v->init && (v->constant || v->folded)) {
        if (v->type->ref()) {
            int p = place(v->init);
            locals[v] = p;
            return p;
        }
        int p = allocate(v->type);
        locals[v] = p;
        init(p, v->type, v->init);
        if (checked) b.emit(ir::Freeze, ir::Void, {p});
        return p;
    }
    fail(b.loc, "cannot access '" + v->name + "' outside its scope",
         eval ? "E.constexpr" : "E.lower");
}
void Lower::guard(int reason, Loc loc) {
    b.loc = std::move(loc);
    if (checked) b.emit(ir::Guard, ir::Void, {b.literal(0, ir::Bool)}, reason);
}
// Track direct scalar accesses on unconditionally evaluated operands. Short
// circuit and conditional branches have their own sequencing boundaries.
void Lower::checkSequencing(Expr a, Expr other, const Loc& loc) {
    if (!checked) return;
    std::unordered_map<Variable*, bool> access;
    bool conflict = false;
    auto walk = [&](auto&& visit, Expr n, bool lhs, bool write) -> void {
        if (!n || conflict) return;
        if (n->kind == N::Name) {
            auto v = n->var;
            if (!v->type->scalar()) return;
            if (lhs)
                access[v] |= write;
            else if (access.contains(v) && (write || access[v]))
                conflict = true;
            return;
        }
        if (n->kind == N::Call || n->kind == N::Indirect || n->kind == N::Address ||
            n->kind == N::Conditional)
            return;
        if (n->kind == N::Binary && (n->text == "&&" || n->text == "||")) return;
        for (size_t i = 0; i < n->children.size(); ++i)
            visit(visit, n->arg(i), lhs, i == 0 && (n->kind == N::Update || n->kind == N::Assign));
    };
    walk(walk, a, true, false);
    walk(walk, other, false, false);
    if (conflict) guard(1, loc);
}
int Lower::place(Expr e) {
    if (bound.contains(e)) return bound.at(e);
    b.loc = e->loc;
    switch (e->kind) {
    case N::Name:
        return variable(e->var);
    case N::String:
        return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->text);
    case N::Function:
        if (!e->fn) fail(e->loc, "unresolved function address");
        return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->fn->symbol);
    case N::Field: {
        auto p = offset(place(e->arg()), e->var->offset);
        if (e->var->type->ref()) return b.emit(ir::Load, ir::Ptr, {p});
        if (checked && e->type->size() > 0) p = b.emit(ir::Bounds, ir::Ptr, {p}, e->type->size());
        return p;
    }
    case N::Deref:
        return value(e->arg());
    case N::TypeId: {
        if (e->children.empty()) return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->text);
        auto address = place(e->arg());
        if (e->arg()->kind == N::Deref) {
            int valid = b.label(), invalid = b.label();
            b.branch(cast(address, ir::Ptr, ir::Bool), valid, invalid);
            b.mark(invalid);
            throwStandard("std::bad_typeid", e->loc);
            b.mark(valid);
        }
        int table = b.emit(ir::Load, ir::Ptr, {address});
        return b.emit(ir::Load, ir::Ptr, {offset(table, 16)});
    }
    case N::Cast:
        if (e->text == "dynamic") return dynamicCast(e);
        if (e->text == "base") return offset(place(e->arg()), int64_t(e->bits));
        return place(e->arg());
    case N::Assign: {
        int dest = 0, rhs = 0;
        if (e->text == "=") {
            rhs = value(e->arg(1));
            dest = place(e->arg());
        } else {
            dest = place(e->arg());
            bound[e->arg()] = dest;
            rhs = value(e->arg(1));
            bound.erase(e->arg());
        }
        b.loc = e->loc;
        store(dest, rhs, e->type);
        return dest;
    }
    case N::Update: {
        auto p = place(e->arg());
        auto t = e->type;
        auto old = load(p, t);
        bool inc = e->text == "++";
        auto kind = t->irType();
        int changed;
        if (t->ptr())
            changed = offset(old, (inc ? 1 : -1) * t->elem->size());
        else {
            auto promoted = ctx.types.promote(t)->irType();
            int v = cast(old, kind, promoted);
            int delta = b.literal(promoted == ir::F64   ? 0x3ff0000000000000ull
                                  : promoted == ir::F32 ? 0x3f800000u
                                                        : 1,
                                  promoted);
            b.loc = e->loc;
            changed = cast(b.emit(inc ? ir::Add : ir::Sub, promoted, {v, delta}), promoted, kind);
        }
        store(p, changed, t);
        return e->bits ? old : p;
    }
    case N::Conditional:
        return select(e, true);
    case N::Call:
    case N::Indirect:
        return call(e);
    case N::BitCast: {
        if (!e->bits) break;
        if (eval && e->text == "runtime") b.emit(ir::Guard, ir::Void, {b.literal(0, ir::Bool)}, 5);
        int src = place(e->arg());
        int dest = allocate(e->type);
        b.loc = e->loc;
        b.emit(ir::Copy, ir::Void, {dest, src}, e->type->size());
        temps.push_back({dest, e->type, e});
        return dest;
    }
    case N::Construct:
    case N::Init: {
        auto dest = allocate(e->type);
        init(dest, e->type, e);
        temps.push_back({dest, e->type, e});
        return dest;
    }
    case N::Binary:
        if (e->text == ",") {
            value(e->arg());
            return place(e->arg(1));
        }
        break;
    default:
        break;
    }
    if (e->type && e->type->scalar()) {
        int p = allocate(e->type);
        auto v = value(e);
        store(p, v, e->type);
        temps.push_back({p, e->type, e});
        return p;
    }
    fail(e->loc, "expression has no storage", "E.lower");
}
int Lower::select(Expr e, bool address, int destination) {
    bool logical = e->kind == N::Binary;
    bool materialize = !address && e->type->object() && !destination;
    if (materialize) destination = allocate(e->type);
    ir::Type t = destination ? ir::Void : address ? ir::Ptr : e->type->irType();
    int result = t == ir::Void ? 0 : b.alloc(ir::size(t), ir::size(t));
    int yes = b.label(), no = b.label(), join = b.label();
    int c = value(e->arg());
    auto split = out.code.size();
    b.branch(c, yes, no);
    for (bool truth : {true, false}) {
        auto start = temps.size();
        b.mark(truth ? yes : no);
        int v = 0;
        if (logical && ((e->text == "&&") != truth))
            v = b.literal(truth, ir::Bool);
        else {
            auto arm = e->arg(logical || truth ? 1 : 2);
            if (arm->kind == N::Throw)
                throwExpression(arm);
            else if (destination)
                init(destination, e->type, arm);
            else
                v = address ? place(arm) : value(arm);
        }
        if (result && !b.ended()) b.emit(ir::Store, ir::Void, {result, v});
        // Temporaries in a selected arm must survive until the enclosing
        // full-expression ends. Null slots on the untaken path suppress
        // cleanup. Move slot initialization into the dominating block.
        if (b.ended()) temps.resize(start);
        for (size_t i = start; i < temps.size(); ++i) {
            auto& life = temps[i];
            auto pos = out.code.size();
            int slot = b.alloc(8, 8);
            b.emit(ir::Store, ir::Void, {slot, b.literal(0, ir::Ptr)});
            std::rotate(out.code.begin() + split, out.code.begin() + pos, out.code.end());
            split += out.code.size() - pos;
            int addr = life.conditional ? b.emit(ir::Load, ir::Ptr, {life.address}) : life.address;
            b.emit(ir::Store, ir::Void, {slot, addr});
            life.address = slot;
            life.conditional = true;
        }
        b.jump(join);
    }
    b.mark(join);
    if (materialize) temps.push_back({destination, e->type, e});
    if (destination) return destination;
    return result ? b.emit(ir::Load, t, {result}) : 0;
}
int Lower::binary(Expr e) {
    auto a = e->arg(), c = e->arg(1);
    auto& op = e->text;
    if (op == "&&" || op == "||") return select(e, false);
    if (op == ",") {
        value(a);
        return value(c);
    }
    if (op != "<<" && op != ">>") checkSequencing(a, c, e->loc);
    int lhs = value(a), rhs = value(c);
    b.loc = e->loc;
    if (a->type->ptr() && (op == "+" || op == "-")) {
        auto scale = a->type->elem->size();
        if (c->type->ptr()) {
            int bytes = checked
                            ? b.emit(ir::Distance, ir::I64, {lhs, rhs})
                            : b.emit(ir::Sub, ir::I64,
                                     {cast(lhs, ir::Ptr, ir::I64), cast(rhs, ir::Ptr, ir::I64)});
            return scale == 1 ? bytes
                              : b.emit(ir::Div, ir::I64, {bytes, b.literal(scale, ir::I64)});
        }
        if (scale != 1) rhs = b.emit(ir::Mul, ir::I64, {rhs, b.literal(scale, ir::I64)});
        if (op == "-") rhs = b.emit(ir::Neg, ir::I64, {rhs});
        return b.emit(ir::Add, ir::Ptr, {lhs, rhs});
    }
    return b.emit(operation(op), e->type->irType(), {lhs, rhs});
}
int Lower::external(const string& symbol, ir::Type t, vector<int> args) {
    return b.emit(ir::Call, t, std::move(args), 0, 0, symbol);
}
int Lower::call(Expr e, int destination) {
    bool indirect = e->kind == N::Indirect;
    Ty signature = indirect ? e->arg()->type->elem : e->fn->type(ctx.types);
    Ty ret = signature->elem;
    bool constructor = e->kind == N::Construct;
    bool materialize = ret->object() && !destination;
    vector<int> args;
    size_t first = 0;
    if (indirect) {
        args.push_back(value(e->arg()));
        ++first;
    }
    if (ret->object()) {
        if (!destination) destination = allocate(ret);
        args.push_back(destination);
    }
    if (constructor)
        args.push_back(destination);
    else if (!indirect && e->fn->method()) {
        int self = place(e->arg());
        if (e->fn->isVirtual && !e->bits) {
            int table = b.emit(ir::Load, ir::Ptr, {self});
            int entry = offset(table, 24 + e->fn->vslot * 16);
            int code = b.emit(ir::Load, ir::Ptr, {entry});
            int delta = b.emit(ir::Load, ir::I64, {offset(entry, 8)});
            self = b.emit(ir::Add, ir::Ptr, {self, delta});
            args.insert(args.begin(), code);
            indirect = true;
        }
        args.push_back(self);
        ++first;
    }
    size_t fixed = signature->params.size() + args.size() - indirect;
    for (size_t i = first; i < e->children.size(); ++i) {
        auto arg = e->arg(i);
        auto formal = i - first < signature->params.size() ? signature->params[i - first] : nullptr;
        if (formal && formal->object()) {
            int copy = allocate(formal);
            init(copy, formal, arg);
            args.push_back(copy);
            temps.push_back({copy, formal});
        } else
            args.push_back(formal && formal->ref() ? place(arg) : value(arg));
    }
    b.loc = e->loc;
    auto id = b.emit(indirect ? ir::Indirect : ir::Call, ret->object() ? ir::Void : ret->irType(),
                     std::move(args), 0, signature->variadic ? int(fixed + 1) : 0,
                     indirect ? "" : e->fn->symbol);
    if (ctx.exceptions &&
        (!e->fn || (!e->fn->noThrow && (e->fn->canPropagate || e->fn->isVirtual))))
        checkException();
    if (materialize) temps.push_back({destination, ret, e});
    return ret->object() || constructor ? destination : id;
}
int Lower::value(Expr e) {
    b.loc = e->loc;
    if (e->kind == N::Name && e->var->folded && (eval || e->var->storage == Storage::Enumerator) &&
        !e->type->isVolatile)
        return value(e->var->folded);
    if (e->lvalue || e->xvalue) {
        auto p = place(e);
        b.loc = e->loc;
        return load(p, e->type);
    }
    auto t = e->type ? e->type->irType() : ir::Void;
    switch (e->kind) {
    case N::Literal:
        return b.literal(e->bits, t);
    case N::Throw:
        throwExpression(e);
        return 0;
    case N::Atomic:
        return atomicExpression(e);
    case N::BitCast:
        if (e->bits) return load(place(e), e->type);
        return b.emit(ir::BitCast, t, {value(e->arg())});
    case N::ExceptionOp:
        return exceptionOperation(e);
    case N::IsConstant:
        return b.literal(eval, ir::Bool);
    case N::Name:
        if (e->var->folded) return value(e->var->folded);
        return load(variable(e->var), e->type);
    case N::Address:
        return place(e->arg());
    case N::Unary: {
        auto x = value(e->arg());
        b.loc = e->loc;
        if (e->text == "+") return x;
        if (e->text == "!") return b.emit(ir::Eq, ir::Bool, {x, b.literal(0, ir::Bool)});
        return b.emit(e->text == "~" ? ir::Not : ir::Neg, t, {x});
    }
    case N::Cast: {
        if (e->text == "dynamic") return dynamicCast(e);
        auto v = value(e->arg());
        b.loc = e->loc;
        if (e->text == "base") return adjustPointer(v, int64_t(e->bits));
        return cast(v, e->arg()->type->irType(), t);
    }
    case N::Binary:
        return binary(e);
    case N::Conditional:
        return select(e, false);
    case N::Update:
        return place(e);
    case N::Construct:
    case N::Init:
        return place(e);
    case N::Call:
    case N::Indirect:
        return call(e);
    case N::New: {
        Ty type = e->type->elem;
        int n = b.literal(type->size(), ir::U64);
        if (e->bits) n = b.emit(ir::Mul, ir::U64, {n, value(e->arg())});
        int p =
            external(checked ? (e->bits ? "__cf_new_array" : "__cf_new") : "malloc", ir::Ptr, {n});
        if (auto initExpr = e->arg(1)) {
            if (!e->bits)
                init(p, type, initExpr);
            else {
                int counter = b.alloc(8, 8);
                b.emit(ir::Store, ir::Void, {counter, b.literal(0, ir::U64)});
                auto top = b.label(), body = b.label(), end = b.label();
                b.mark(top);
                int index = b.emit(ir::Load, ir::U64, {counter});
                b.branch(b.emit(ir::Lt, ir::Bool, {index, n}), body, end);
                b.mark(body);
                int addr = b.emit(ir::Add, ir::Ptr, {p, cast(index, ir::U64, ir::I64)});
                b.emit(ir::Store, ir::Void, {addr, b.literal(0, ir::U8)});
                int next = b.emit(ir::Add, ir::U64, {index, b.literal(1, ir::U64)});
                b.emit(ir::Store, ir::Void, {counter, next});
                b.jump(top);
                b.mark(end);
            }
        }
        return p;
    }
    case N::Delete: {
        int p = value(e->arg());
        auto t = e->arg()->type->elem;
        if (t->object() && !e->bits) {
            auto body = b.label(), end = b.label();
            b.branch(cast(p, ir::Ptr, ir::Bool), body, end);
            b.mark(body);
            if (t->record->virtualDestructor) {
                int table = b.emit(ir::Load, ir::Ptr, {p});
                int delta = b.emit(ir::Load, ir::I64, {table});
                int top = b.emit(ir::Add, ir::Ptr, {p, delta});
                int destructor = b.emit(ir::Load, ir::Ptr, {offset(table, 8)});
                b.emit(ir::Indirect, ir::Void, {destructor, top});
                external(checked ? "__cf_delete" : "free", ir::Void, {top});
                b.jump(end);
                b.mark(end);
                return 0;
            }
            destroy(p, t);
            b.jump(end);
            b.mark(end);
        }
        return external(checked ? (e->bits ? "__cf_delete_array" : "__cf_delete") : "free",
                        ir::Void, {p});
    }
    case N::Trap:
        if (e->text == "constant-diagnostic" && eval)
            return external("__cf_constexpr_error", ir::Void, {value(e->arg())});
        if (e->text == "precondition") {
            int valid = value(e->arg());
            b.loc = e->loc;
            if (checked)
                b.emit(ir::Guard, ir::Void, {valid}, 3);
            else {
                int ok = b.label(), bad = b.label();
                b.branch(valid, ok, bad);
                b.mark(bad);
                b.emit(ir::Trap);
                b.mark(ok);
            }
            return 0;
        }
        b.emit(ir::Trap);
        return 0;
    default:
        fail(e->loc, "cannot lower expression '" + string(nodeName(e->kind)) + "'", "E.lower");
    }
}
} // namespace cf::front
