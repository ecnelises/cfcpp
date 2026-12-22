#include "front/lower.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
void Lower::init(int p, Ty type, Expr e) {
    if (type->ref()) {
        b.emit(ir::Store, ir::Void, {p, place(e)});
        return;
    }
    if (e->kind == N::Construct) {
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
                auto field = type->record->fields.at(i);
                init(offset(p, field->offset), field->type, child);
            }
        }
    } else if (type->array() && e->kind == N::String) {
        b.emit(ir::Copy, ir::Void, {p, place(e)}, e->type->size());
        if (type->size() > e->type->size())
            b.emit(ir::Fill, ir::Void, {offset(p, e->type->size()), b.literal(0, ir::U8)},
                   type->size() - e->type->size());
    } else
        store(p, value(e), type);
}
void Lower::declare(Variable* v) {
    b.loc = v->loc;
    if (v->type->ref()) {
        int addr = place(v->init);
        locals[v] = addr;
        if (v->init->kind == N::Construct || v->init->kind == N::Init)
            live.push_back({addr, v->type->elem});
        return;
    }
    int p = allocate(v->type);
    locals[v] = p;
    if (v->init) init(p, v->type, v->init);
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
                if (f->type->aggregate()) destroy(offset(p, f->offset), f->type);
            }
    } else if (type->array() && type->elem->object()) {
        for (int i = type->count - 1; i >= 0; --i)
            destroy(offset(p, int64_t(i) * type->elem->size()), type->elem);
    }
}
void Lower::cleanup(size_t keep) {
    if (b.ended()) return;
    for (size_t i = live.size(); i > keep; --i) {
        auto [p, t] = live[i - 1];
        destroy(p, t);
        if (checked) b.emit(ir::End, ir::Void, {p});
    }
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
        b.branch(value(cond), body, end);
    else
        b.jump(body);
    b.mark(body);
    statement(e->arg(isFor ? 3 : 1));
    b.jump(step);
    b.mark(step);
    if (isFor && e->arg(2)) value(e->arg(2));
    b.jump(test);
    b.mark(end);
    exits.pop_back();
    next.pop_back();
    cleanup(start);
    live.resize(start);
}
void Lower::switchStatement(Expr e) {
    int end = b.label(), fallback = end;
    int v = value(e->arg());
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
    case N::Decl:
        if (e->var->storage == Storage::Field)
            init(offset(object, e->var->offset), e->var->type, e->arg());
        else
            declare(e->var);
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
        cleanup(0);
        b.loc = e->loc;
        b.emit(ir::Ret, ir::Void, v ? vector<int>{v} : vector<int>{});
        break;
    }
    case N::If: {
        int yes = b.label(), no = b.label(), end = b.label();
        b.branch(value(e->arg()), yes, no);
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
        else if (e->type->object())
            destroy(value(e), e->type);
        else
            value(e);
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
        if (t->ref())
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
