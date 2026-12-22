#include "front/lower.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
void Lower::init(int p, Ty type, Expr e) {
    if (type->ref()) {
        b.emit(ir::Store, ir::Void, {p, place(e)});
        return;
    }
    if (e->kind == N::Init && e->text == "initializer_list") {
        auto typeOf = type->record->fields[0]->type->elem;
        int n = int(e->children.size());
        auto data = n ? b.alloc(n * typeOf->size(), typeOf->align()) : b.literal(0, ir::Ptr);
        for (int i = 0; i < n; ++i)
            init(offset(data, i * typeOf->size()), typeOf, e->arg(i));
        if (n) {
            temps.push_back({data, ctx.types.array(typeOf, n, e->loc), e});
            if (checked) b.emit(ir::Freeze, ir::Void, {data});
        }
        b.emit(ir::Store, ir::Void, {p, data});
        b.emit(ir::Store, ir::Void, {offset(p, 8), b.literal(n, ir::U64)});
        return;
    }
    if (type->object() && e->kind != N::Construct && e->kind != N::Init &&
        (e->lvalue || e->xvalue)) {
        Function* copy = nullptr;
        for (auto fn : type->record->methods) {
            if (!fn->ctor || fn->params.size() != 1) continue;
            auto param = fn->params.front()->type;
            if (!param->ref() || param->elem->plain != type->plain) continue;
            if (param->k == K::RRef) {
                if (e->xvalue) {
                    copy = fn;
                    break;
                }
            } else
                copy = fn;
        }
        if (copy) {
            if (copy->isDeleted) fail(e->loc, "copy uses a deleted constructor", "E.copy.deleted");
            external(copy->symbol, ir::Void, {p, place(e)});
            return;
        }
    }
    if (e->kind == N::Conditional && type->object() && !e->lvalue && !e->xvalue) {
        select(e, false, p);
    } else if (e->kind == N::Construct) {
        if (e->fn)
            call(e, p);
        else
            init(p, type, e->arg());
    } else if (type->object() && (e->kind == N::Call || e->kind == N::Indirect) && !e->lvalue &&
               !e->xvalue) {
        call(e, p);
    } else if (e->kind == N::Init && type->aggregate()) {
        b.emit(ir::Fill, ir::Void, {p, b.literal(0, ir::U8)}, type->size());
        for (size_t i = 0; i < e->children.size(); ++i) {
            auto child = e->arg(i);
            if (type->array())
                init(offset(p, i * type->elem->size()), type->elem, child);
            else {
                auto field = e->var ? e->var : type->record->fields.at(i);
                init(offset(p, field->offset), field->type, child);
            }
        }
        if (type->object()) setDynamicType(p, type->record);
    } else if (type->array() && e->kind == N::String) {
        b.emit(ir::Copy, ir::Void, {p, place(e)}, e->type->size());
        if (type->size() > e->type->size())
            b.emit(ir::Fill, ir::Void, {offset(p, e->type->size()), b.literal(0, ir::U8)},
                   type->size() - e->type->size());
    } else {
        store(p, value(e), type);
        if (type->object()) setDynamicType(p, type->record);
    }
}
void Lower::globals(const Vars& vars) {
    out.name = ".Lcf.init";
    out.local = true;
    out.startup = 1;
    for (auto v : vars)
        global(*v);
    if (!b.ended()) b.emit(ir::Ret);
}
void Lower::finalizer(Variable& v) {
    out.name = v.finalizer;
    out.local = true;
    b.loc = v.loc;
    destroy(b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.symbol), v.type);
    b.emit(ir::Ret);
}
void Lower::finalizeAll() {
    out.name = ".Lcf.fini";
    out.local = true;
    out.startup = -1;
    int count = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.registered");
    int stack = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.destructors");
    int test = b.label(), pop = b.label(), done = b.label();
    b.mark(test);
    int used = b.emit(ir::Load, ir::I64, {count});
    b.branch(cast(used, ir::I64, ir::Bool), pop, done);
    b.mark(pop);
    int index = b.emit(ir::Sub, ir::I64, {used, b.literal(8, ir::I64)});
    b.emit(ir::Store, ir::Void, {count, index});
    int slot = b.emit(ir::Add, ir::Ptr, {stack, index});
    b.emit(ir::Indirect, ir::Void, {b.emit(ir::Load, ir::Ptr, {slot})});
    b.jump(test);
    b.mark(done);
    b.emit(ir::Ret);
}
void Lower::global(Variable& v) {
    b.loc = v.loc;
    int state = 0, done = 0;
    if (v.blockStatic || v.inlineStorage) {
        // State 0 is uninitialized, 1 is owned by the initializing thread,
        // 2 publishes the completed object. An exception restores state 0.
        state = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.symbol + ".guard");
        int retry = b.label(), body = b.label(), wait = b.label();
        done = b.label();
        auto zero = b.literal(0, ir::U8), locked = b.literal(1, ir::U8),
             complete = b.literal(2, ir::U8);
        b.jump(retry);
        b.mark(retry);
        int seen = b.emit(ir::AtomicCompare, ir::U8, {state, zero, locked});
        b.branch(b.emit(ir::Eq, ir::Bool, {seen, zero}), body, wait);
        b.mark(wait);
        if (checked) b.emit(ir::Guard, ir::Void, {b.emit(ir::Ne, ir::Bool, {seen, locked})}, 4);
        b.branch(b.emit(ir::Eq, ir::Bool, {seen, complete}), done, retry);
        b.mark(body);
        initializingGuard = state;
    }
    if (v.init && !v.image) {
        int p = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.symbol);
        init(p, v.type, v.init);
        finishTemps();
        if (checked && (v.type->isConst || v.type->ref())) b.emit(ir::Freeze, ir::Void, {p});
    }
    // Register only after construction completes. Local statics can initialize
    // in an order unrelated to their declarations, or never initialize at all.
    if (!v.finalizer.empty()) {
        int count = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.registered");
        int stack = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.destructors");
        int used = b.emit(ir::Load, ir::I64, {count});
        int slot = b.emit(ir::Add, ir::Ptr, {stack, used});
        b.emit(ir::Store, ir::Void, {slot, b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.finalizer)});
        int next = b.emit(ir::Add, ir::I64, {used, b.literal(8, ir::I64)});
        b.emit(ir::Store, ir::Void, {count, next});
    }
    if (state) {
        b.emit(ir::AtomicStore, ir::Void, {state, b.literal(2, ir::U8)});
        initializingGuard = 0;
    }
    if (done) b.mark(done);
}
void Lower::declare(Variable* v) {
    if (v->storage == Storage::Global) {
        if ((!v->image && v->init) || (!eval && !v->finalizer.empty())) global(*v);
        return;
    }
    b.loc = v->loc;
    auto start = temps.size();
    if (v->type->ref()) {
        locals[v] = place(v->init);
        extend(v->init, start);
        return;
    }
    int p = allocate(v->type);
    locals[v] = p;
    if (v->init) {
        init(p, v->type, v->init);
        if (v->init->kind == N::Init) extend(v->init, start);
    }
    if (checked && v->type->isConst && !v->type->object()) b.emit(ir::Freeze, ir::Void, {p});
    live.push_back({p, v->type});
}
void Lower::destroy(int p, Ty type) {
    if (type->object()) {
        for (auto f : type->record->methods)
            if (f->dtor) {
                external(f->symbol, ir::Void, {p});
                break;
            }
        if (!type->record->isUnion)
            for (auto it = type->record->fields.rbegin(); it != type->record->fields.rend(); ++it) {
                auto f = *it;
                if (f->type->aggregate()) {
                    int address = offset(p, f->offset);
                    if (f->isBase) setDynamicType(address, f->type->record);
                    destroy(address, f->type);
                }
            }
    } else if (type->array() && type->elem->object()) {
        for (int i = type->count - 1; i >= 0; --i)
            destroy(offset(p, int64_t(i) * type->elem->size()), type->elem);
    }
}
// A reference can extend a temporary through a subobject, a cast, a
// conditional glvalue or the right operand of the built-in comma operator.
// In particular, do not follow a reference returned from a function.
void Lower::extend(Expr e, size_t start) {
    if (!e) return;
    if ((e->kind == N::Field && !e->var->type->ref()) || e->kind == N::Cast)
        return extend(e->arg(), start);
    if (e->kind == N::Conditional && (e->xvalue || e->lvalue)) {
        extend(e->arg(1), start);
        extend(e->arg(2), start);
        return;
    }
    if (e->kind == N::Binary && e->text == ",") return extend(e->arg(1), start);
    if (e->kind == N::Construct && !e->fn && e->text == "temporary") extend(e->arg(), start);
    if (e->kind == N::Init && e->type->object() && e->text != "initializer_list") {
        for (size_t i = 0; i < e->children.size(); ++i)
            if (e->type->record->fields[i]->type->ref()) extend(e->arg(i), start);
    }
    for (auto it = temps.begin() + start; it != temps.end();) {
        if (it->origin == e) {
            live.push_back(*it);
            it = temps.erase(it);
        } else
            ++it;
    }
}
void Lower::endLifetime(Lifetime life) {
    if (!life.type) {
        endHandler(life.address, life.previousHandler);
        return;
    }
    int p = life.address, done = 0;
    if (life.conditional) {
        int body = b.label();
        done = b.label();
        p = b.emit(ir::Load, ir::Ptr, {p});
        b.branch(cast(p, ir::Ptr, ir::Bool), body, done);
        b.mark(body);
    }
    destroy(p, life.type);
    if (checked) b.emit(ir::End, ir::Void, {p});
    if (done) b.mark(done);
}
void Lower::cleanup(size_t keep) {
    if (b.ended()) return;
    for (size_t i = live.size(); i > keep; --i)
        endLifetime(live[i - 1]);
}
void Lower::finishTemps(size_t keep) {
    if (!b.ended())
        for (size_t i = temps.size(); i > keep; --i)
            endLifetime(temps[i - 1]);
    temps.resize(keep);
}
int Lower::fullExpression(Expr expr) {
    auto start = temps.size();
    int id = value(expr);
    finishTemps(start);
    return id;
}
void Lower::loop(Expr e) {
    bool isFor = e->kind == N::For, post = e->kind == N::Do;
    auto start = live.size();
    int test = b.label(), body = b.label(), step = b.label(), end = b.label();
    if (isFor && e->arg()) statement(e->arg());
    exits.push_back({end, live.size()});
    next.push_back({step, live.size()});
    auto cond = e->arg(isFor ? 1 : 0);
    b.jump(post ? body : test);
    b.mark(test);
    if (cond)
        b.branch(fullExpression(cond), body, end);
    else
        b.jump(body);
    b.mark(body);
    statement(e->arg(isFor ? 3 : 1));
    b.jump(step);
    b.mark(step);
    if (isFor && e->arg(2)) fullExpression(e->arg(2));
    b.jump(test);
    b.mark(end);
    exits.pop_back();
    next.pop_back();
    cleanup(start);
    live.resize(start);
}
void Lower::switchStatement(Expr e) {
    int end = b.label(), fallback = end;
    int v = fullExpression(e->arg());
    auto t = e->arg()->type->irType();
    std::unordered_set<uint64_t> seen;
    std::function<void(Expr)> gather = [&](Expr node) {
        if (!node || node->kind == N::Switch || node->type) return;
        if (node->kind == N::Case) {
            int label = cases[node] = b.label();
            if (node->text == "default") {
                if (fallback != end) fail(node->loc, "multiple default labels");
                fallback = label;
            } else {
                uint64_t n = ir::normalize(node->bits, t);
                if (!seen.insert(n).second) fail(node->loc, "duplicate case value");
                int skip = b.label();
                b.branch(b.emit(ir::Eq, ir::Bool, {v, b.literal(n, t)}), label, skip);
                b.mark(skip);
            }
        }
        for (auto child : node->children)
            gather(child);
    };
    gather(e->arg(1));
    b.jump(fallback);
    exits.push_back({end, live.size()});
    statement(e->arg(1));
    b.jump(end);
    exits.pop_back();
    b.mark(end);
}
void Lower::statement(Expr e) {
    if (!e) return;
    b.loc = e->loc;
    switch (e->kind) {
    case N::Empty:
        break;
    case N::Block: {
        auto start = live.size();
        for (auto child : e->children)
            statement(child);
        if (e->text != "declarations") {
            cleanup(start);
            live.resize(start);
        }
        break;
    }
    case N::Try:
        tryBlock(e);
        break;
    case N::SetDynamic:
        setDynamicType(object, source->owner);
        break;
    case N::Decl:
        if (e->var->storage == Storage::Field) {
            int slot = offset(object, e->var->offset);
            init(slot, e->var->type, e->arg());
            if (e->var->type->aggregate()) constructing.emplace_back(slot, e->var->type);
        } else
            declare(e->var);
        finishTemps();
        break;
    case N::Return: {
        int v = 0;
        if (!e->children.empty()) {
            if (source->result->object())
                init(resultAddress, source->result, e->arg());
            else if (source->result->ref())
                v = place(e->arg());
            else
                v = value(e->arg());
        }
        finishTemps();
        cleanup(0);
        b.loc = e->loc;
        b.emit(ir::Ret, ir::Void, v ? vector<int>{v} : vector<int>{});
        break;
    }
    case N::If: {
        int yes = b.label(), no = b.label(), end = b.label();
        b.branch(fullExpression(e->arg()), yes, no);
        b.mark(yes);
        statement(e->arg(1));
        b.jump(end);
        b.mark(no);
        statement(e->arg(2));
        b.jump(end);
        b.mark(end);
        break;
    }
    case N::While:
    case N::Do:
    case N::For:
        loop(e);
        break;
    case N::Switch:
        switchStatement(e);
        break;
    case N::Case:
        b.mark(cases.at(e));
        statement(e->arg());
        break;
    case N::Break:
    case N::Continue: {
        auto dest = (e->kind == N::Break ? exits : next).back();
        cleanup(dest.keep);
        b.jump(dest.label);
        break;
    }
    case N::Label:
    case N::Goto: {
        if (!labels.contains(e->text)) labels[e->text] = b.label();
        int label = labels.at(e->text);
        if (e->kind == N::Label) {
            if (!defined.insert(e->text).second) fail(e->loc, "duplicate label '" + e->text + "'");
            b.mark(label);
            statement(e->arg());
        } else
            b.jump(label);
        break;
    }
    default:
        if (e->lvalue && !e->type->isVolatile)
            place(e);
        else
            value(e);
        finishTemps();
    }
}
void Lower::function(Function& f) {
    source = &f;
    out.name = f.symbol;
    out.result = f.result->object() ? ir::Void : f.result->irType();
    out.variadic = f.variadic;
    out.local = f.local;
    out.weak = f.weak;
    out.constant = f.constant;
    b.loc = f.loc;
    auto argument = [&](ir::Type t) {
        int number = out.params.size();
        out.params.push_back(t);
        return b.emit(ir::Arg, t, {}, number);
    };
    if (f.result->object()) resultAddress = argument(ir::Ptr);
    if (f.method()) {
        object = argument(ir::Ptr);
        if (f.self) {
            locals[f.self] = b.alloc(8, 8);
            b.emit(ir::Store, ir::Void, {locals.at(f.self), object});
        }
    }
    for (auto v : f.params) {
        auto t = v->type;
        int param = argument(t->irType());
        if (t->ref() || t->object())
            locals[v] = param;
        else {
            auto dst = locals[v] = allocate(t);
            store(dst, param, t);
            live.push_back({dst, t});
        }
    }
    statement(f.body);
    if (!b.ended()) {
        cleanup(0);
        b.loc = f.loc;
        if (f.name == "main")
            b.emit(ir::Ret, ir::Void, {b.literal(0)});
        else if (f.result->k == K::Void)
            b.emit(ir::Ret);
        else {
            guard(2, f.loc);
            b.emit(ir::Trap);
        }
    }
    for (auto& [label, id] : labels)
        if (!defined.contains(label)) fail(f.loc, "undefined label '" + label + "'", "E.jump");
}
} // namespace cf::front
