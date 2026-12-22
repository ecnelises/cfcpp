#include "front/lower.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
namespace {
// State is shared across translation units. It contains the exception in
// transit, the innermost handled exception and the uncaught exception count.
// Each independent record holds descriptor, destructor, handler link, reference
// count and aligned payload. The payload is never copied during propagation.
constexpr int active = 8, uncaught = 16;
constexpr int disposer = 8, refs = 24, payload = 32;
constexpr auto stateName = "__cf_eh_state";
constexpr auto reserveName = ".Lcf.eh.reserve";
constexpr auto releaseName = ".Lcf.eh.release";
string destructorName(Ty type) {
    return ".Lcf.eh.destroy." + hexBytes(type->plain->name);
}
void terminate(Lower& l) {
    if (l.checked) l.external("__cf_terminate", ir::Void, {});
    l.b.emit(ir::Trap);
}
int adjustCount(Lower& l, int p, int delta) {
    auto& b = l.b;
    auto old = b.emit(ir::Load, ir::I32, {p});
    auto next = b.emit(ir::Add, ir::I32, {old, b.literal(delta)});
    b.emit(ir::Store, ir::Void, {p, next});
    return next;
}
bool escapes(Expr e) {
    if (!e) return false;
    if (e->kind == N::Throw || e->kind == N::Indirect ||
        (e->kind == N::ExceptionOp && e->text == "rethrow") ||
        (e->kind == N::Cast && e->text == "dynamic" && (e->lvalue || e->xvalue)) ||
        (e->kind == N::TypeId && !e->children.empty() && e->arg()->kind == N::Deref))
        return true;
    if (e->fn && (e->kind == N::Call || e->kind == N::Construct) && !e->fn->noThrow &&
        (e->fn->isVirtual || e->fn->canPropagate))
        return true;
    for (auto child : e->children)
        if (escapes(child)) return true;
    return false;
}
// A freestanding target need not have malloc. Each throwing unit owns a pool
// whose records remain live in callers. Clearing the first word after the last
// handler releases the record back to its originating pool.
void nativeState(Context& ctx, ir::Module& module, int stride) {
    module.data.push_back({".Lcf.eh.state", string(32, 0), 16, true});
    Lower state(ctx, module);
    state.out.name = stateName;
    state.out.result = ir::Ptr;
    state.out.weak = true;
    auto address = state.b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.eh.state");
    state.b.emit(ir::Ret, ir::Void, {address});
    if (!stride) return;
    if (stride > (1 << 20)) fail("exception object exceeds native implementation limit");
    int capacity = 16;
    module.data.push_back({".Lcf.eh.pool", string(capacity * stride, 0), 16, true});
    Lower pool(ctx, module);
    pool.out.name = reserveName;
    pool.out.result = ir::Ptr;
    pool.out.local = true;
    auto& b = pool.b;
    int base = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.eh.pool");
    int limit = pool.offset(base, capacity * stride);
    int slot = b.alloc(8, 8);
    b.emit(ir::Store, ir::Void, {slot, base});
    int test = b.label(), step = b.label(), success = b.label(), full = b.label();
    b.jump(test);
    b.mark(test);
    int p = b.emit(ir::Load, ir::Ptr, {slot});
    b.branch(pool.cast(b.emit(ir::Load, ir::Ptr, {p}), ir::Ptr, ir::Bool), step, success);
    b.mark(step);
    int next = pool.offset(p, stride);
    b.emit(ir::Store, ir::Void, {slot, next});
    b.branch(b.emit(ir::Eq, ir::Bool, {next, limit}), full, test);
    b.mark(full);
    b.emit(ir::Trap);
    b.mark(success);
    b.emit(ir::Ret, ir::Void, {p});
}
void releaseFunction(Context& ctx, ir::Module& module, bool eval) {
    Lower code(ctx, module, eval);
    code.out.name = releaseName;
    code.out.params = {ir::Ptr};
    code.out.local = true;
    code.out.constant = true;
    auto& b = code.b;
    int p = b.emit(ir::Arg, ir::Ptr);
    int count = adjustCount(code, code.offset(p, refs), -1);
    int last = b.label(), destroy = b.label(), release = b.label(), done = b.label();
    b.branch(code.cast(count, ir::I32, ir::Bool), done, last);
    b.mark(last);
    int callback = b.emit(ir::Load, ir::Ptr, {code.offset(p, disposer)});
    b.branch(code.cast(callback, ir::Ptr, ir::Bool), destroy, release);
    b.mark(destroy);
    b.emit(ir::Indirect, ir::Void, {callback, code.offset(p, payload)});
    b.jump(release);
    b.mark(release);
    if (code.checked)
        code.external("__cf_delete", ir::Void, {p});
    else
        b.emit(ir::Store, ir::Void, {p, b.literal(0, ir::Ptr)});
    b.jump(done);
    b.mark(done);
    b.emit(ir::Ret);
}
} // namespace

void emitExceptions(Context& ctx, ir::Module& module, bool eval) {
    if (!ctx.exceptions) return;
    for (auto& fn : ctx.functions)
        fn.canPropagate = !fn.body && !fn.cLink && !fn.noThrow;
    bool changed;
    do {
        changed = false;
        for (auto& fn : ctx.functions) {
            if (!fn.canPropagate && !fn.noThrow && escapes(fn.body)) {
                fn.canPropagate = true;
                changed = true;
            }
        }
    } while (changed);
    std::map<string, Ty> thrown;
    for (auto& e : ctx.nodes) {
        Ty t = nullptr;
        if (e.kind == N::Throw && !e.children.empty())
            t = e.arg()->type->plain;
        else if (e.kind == N::Cast && e.text == "dynamic" && (e.lvalue || e.xvalue) &&
                 ctx.names.contains("std::bad_cast"))
            t = ctx.names.at("std::bad_cast");
        else if (e.kind == N::TypeId && !e.children.empty() && e.arg()->kind == N::Deref &&
                 ctx.names.contains("std::bad_typeid"))
            t = ctx.names.at("std::bad_typeid");
        if (t) {
            t->needsInfo = true;
            thrown.emplace(t->name, t);
        }
    }
    int stride = 0;
    for (auto& [name, t] : thrown) {
        stride = std::max(stride, int(alignUp(payload + t->size(), 16)));
        if (!t->object()) continue;
        Lower thunk(ctx, module, eval);
        thunk.out.name = destructorName(t);
        thunk.out.local = true;
        thunk.out.constant = true;
        thunk.out.params = {ir::Ptr};
        thunk.b.loc = t->record->loc;
        int value = thunk.b.emit(ir::Arg, ir::Ptr);
        thunk.destroy(value, t);
        thunk.b.emit(ir::Ret);
    }
    if (module.target.arch != Target::VM) nativeState(ctx, module, stride);
    releaseFunction(ctx, module, eval);
}
int Lower::exceptionState() {
    return external(stateName, ir::Ptr, {});
}
void Lower::releaseException(int frame) {
    external(releaseName, ir::Void, {frame});
}
void Lower::endHandler(int frame, int old) {
    int state = exceptionState();
    b.emit(ir::Store, ir::Void, {offset(state, active), old});
    releaseException(frame);
}
void Lower::propagate(int frame) {
    // A destructor may call other functions or throw and locally handle a
    // second exception. Keep this record in SSA until local unwinding ends.
    for (auto i = temps.rbegin(); i != temps.rend(); ++i)
        endLifetime(*i);
    for (int partial : partialExceptions)
        releaseException(partial);
    if (initializingGuard)
        b.emit(ir::AtomicStore, ir::Void, {initializingGuard, b.literal(0, ir::U8)});
    cleanup(handlers.empty() ? 0 : handlers.back().keep);
    if (handlers.empty()) {
        for (auto i = constructing.rbegin(); i != constructing.rend(); ++i)
            destroy(i->first, i->second);
    }
    if (handlers.empty() && (!source || source->noThrow || source->name == "main")) {
        terminate(*this);
        return;
    }
    b.emit(ir::Store, ir::Void, {exceptionState(), frame});
    if (!handlers.empty())
        b.jump(handlers.back().label);
    else if (out.result == ir::Void)
        b.emit(ir::Ret);
    else
        b.emit(ir::Ret, ir::Void, {b.literal(0, out.result)});
}
void Lower::checkException() {
    int state = exceptionState();
    int pending = b.emit(ir::Load, ir::Ptr, {state});
    int failed = b.label(), success = b.label();
    b.branch(cast(pending, ir::Ptr, ir::Bool), failed, success);
    b.mark(failed);
    b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
    propagate(pending);
    b.mark(success);
}
void Lower::throwObject(Ty type, Expr operand, Loc loc) {
    b.loc = loc;
    int frame = checked ? external("__cf_eh_allocate", ir::Ptr,
                                   {b.literal(payload + type->size(), ir::U64)})
                        : external(reserveName, ir::Ptr, {});
    auto descriptor = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, infoSymbol(type));
    b.emit(ir::Store, ir::Void, {frame, descriptor});
    int callback = type->object() ? b.emit(ir::Addr, ir::Ptr, {}, 0, 0, destructorName(type))
                                  : b.literal(0, ir::Ptr);
    b.emit(ir::Store, ir::Void, {offset(frame, disposer), b.literal(0, ir::Ptr)});
    partialExceptions.push_back(frame);
    b.emit(ir::Store, ir::Void, {offset(frame, refs), b.literal(1)});
    auto slot = offset(frame, payload);
    if (operand)
        init(slot, type, operand);
    else {
        b.emit(ir::Fill, ir::Void, {slot, b.literal(0, ir::U8)}, type->size());
        if (type->object()) setDynamicType(slot, type->record);
    }
    partialExceptions.pop_back();
    b.emit(ir::Store, ir::Void, {offset(frame, disposer), callback});
    b.loc = loc;
    adjustCount(*this, offset(exceptionState(), uncaught), 1);
    propagate(frame);
}
void Lower::throwStandard(string name, Loc loc) {
    if (!ctx.names.contains(name)) {
        terminate(*this);
        return;
    }
    throwObject(ctx.names.at(name), nullptr, loc);
}
int Lower::exceptionOperation(Expr e) {
    if (e->text == "count") return b.emit(ir::Load, ir::I32, {offset(exceptionState(), uncaught)});
    if (e->text == "terminate") {
        terminate(*this);
        return 0;
    }
    int frame = e->text == "current" ? b.emit(ir::Load, ir::Ptr, {offset(exceptionState(), active)})
                                     : value(e->arg());
    int valid = b.label(), done = b.label();
    b.branch(cast(frame, ir::Ptr, ir::Bool), valid, done);
    b.mark(valid);
    if (e->text == "release")
        releaseException(frame);
    else
        adjustCount(*this, offset(frame, refs), 1);
    if (e->text == "rethrow") {
        adjustCount(*this, offset(exceptionState(), uncaught), 1);
        propagate(frame);
        b.mark(done);
        terminate(*this);
        return 0;
    }
    b.jump(done);
    b.mark(done);
    return e->text == "current" ? frame : 0;
}
void Lower::throwExpression(Expr e) {
    if (!e->children.empty()) {
        throwObject(e->arg()->type->plain, e->arg(), e->loc);
        return;
    }
    int state = exceptionState();
    int frame = b.emit(ir::Load, ir::Ptr, {offset(state, active)});
    int valid = b.label(), invalid = b.label();
    b.branch(cast(frame, ir::Ptr, ir::Bool), valid, invalid);
    b.mark(invalid);
    terminate(*this);
    b.mark(valid);
    adjustCount(*this, offset(frame, refs), 1);
    adjustCount(*this, offset(state, uncaught), 1);
    propagate(frame);
}

void Lower::tryBlock(Expr e) {
    int dispatch = b.label(), done = b.label();
    size_t start = live.size();
    handlers.push_back({dispatch, start});
    statement(e->arg());
    handlers.pop_back();
    b.jump(done);
    b.mark(dispatch);
    int state = exceptionState();
    int frame = b.emit(ir::Load, ir::Ptr, {state});
    b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
    int descriptor = b.emit(ir::Load, ir::Ptr, {frame});
    int value = offset(frame, payload);
    bool catchAll = false;
    for (size_t i = 1; i < e->children.size(); ++i) {
        auto handler = e->arg(i);
        auto var = handler->var;
        b.loc = handler->loc;
        int next = b.label(), matched = 0;
        if (var) {
            int hit = b.label();
            matched =
                external(".Lcf.rtti.find", ir::Ptr, {descriptor, value, place(handler->arg(1))});
            b.branch(cast(matched, ir::Ptr, ir::Bool), hit, next);
            b.mark(hit);
        } else
            catchAll = true;
        auto link = offset(state, active);
        int old = b.emit(ir::Load, ir::Ptr, {link});
        b.emit(ir::Store, ir::Void, {link, frame});
        adjustCount(*this, offset(state, uncaught), -1);
        live.push_back({frame, nullptr, nullptr, false, old});
        if (var) {
            if (var->type->ref())
                locals[var] = matched;
            else {
                auto dest = allocate(var->type);
                locals[var] = dest;
                if (var->type->object()) {
                    Node expression{N::Unresolved, var->loc, var->type};
                    expression.lvalue = true;
                    bound[&expression] = matched;
                    init(dest, var->type, &expression);
                    bound.erase(&expression);
                } else
                    store(dest, load(matched, var->type), var->type);
                live.push_back({dest, var->type});
            }
        }
        statement(handler->arg());
        cleanup(start);
        live.resize(start);
        b.jump(done);
        if (var) b.mark(next);
    }
    if (!catchAll) propagate(frame);
    b.mark(done);
}
} // namespace cf::front
