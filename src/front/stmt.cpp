#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Expr Parser::compound(bool scope) {
    auto loc = need("{").loc;
    if (scope) push();
    Args children;
    while (!take("}")) {
        if (done()) error("expected '}'");
        children.push_back(statement());
    }
    if (scope) leave();
    return ctx.make(N::Block, loc, nullptr, std::move(children));
}
Expr Parser::condition() {
    return boolean(expression());
}
Expr Parser::statement() {
    Depth guard(*this);
    attributes();
    auto loc = peek().loc;
    if (is("{")) return compound();
    if (is("try")) return tryBlock();
    if (take(";")) return empty(loc);
    if (take("return")) {
        Expr e = nullptr;
        if (!is(";")) e = is("{") ? braced() : expression();
        need(";");
        if (auto pattern = fn->returnPattern) {
            bool empty = !e || (e->type && e->type->k == K::Void);
            if (empty && pattern->k != K::Auto)
                diagnostic(loc, "cannot deduce return type from void", "E.deduction.return");
            auto next = empty ? ty[K::Void] : deduce(pattern, e, loc);
            if (!fn->result->placeholder() && fn->result != next)
                diagnostic(loc, "inconsistent deduced return types", "E.deduction.return");
            fn->result = next;
        }
        if (fn->result->k == K::Void) {
            if (e && (!e->type || e->type->k != K::Void || fn->ctor || fn->dtor))
                diagnostic(loc, "value returned from a void function", "E.return");
        } else {
            if (!e) diagnostic(loc, "missing return value", "E.return");
            e = initialize(fn->result, e, e->kind == N::Init);
        }
        return ctx.make(N::Return, loc, nullptr, e ? Args{e} : Args{});
    }
    auto substatement = [&] {
        push();
        auto s = statement();
        leave();
        return s->kind == N::Block ? s : ctx.make(N::Block, s->loc, nullptr, {s});
    };
    if (take("if")) {
        bool ce = take("constexpr");
        bool reverse = take("!");
        bool immediate = take("consteval");
        if (reverse && !immediate) error("expected consteval");
        push();
        Expr init = nullptr, cond = nullptr;
        if (immediate) {
            since(23, loc, "if consteval");
            cond = ctx.make(N::IsConstant, loc, ty[K::Bool]);
            if (reverse) cond = unary("!", cond, loc);
            if (!is("{")) error("if consteval requires a compound statement");
        } else {
            need("(");
            if (declStart()) {
                size_t scan = pos;
                while (scan < tokens.size() && !tokens[scan].is(";") && !tokens[scan].is(")"))
                    ++scan;
                if (scan < tokens.size() && tokens[scan].is(";")) init = declaration(false);
            }
            auto expr = expression();
            if (!init && take(";")) {
                init = expr;
                expr = expression();
            }
            cond = boolean(expr);
            need(")");
        }
        Expr yes = nullptr, no = nullptr;
        if (ce) {
            bool choose = constant(ctx, cond) != 0;
            cond = literal(loc, choose, K::Bool);
            if (choose)
                yes = substatement();
            else {
                skipStatement();
                yes = empty(loc);
            }
            if (take("else")) {
                if (choose)
                    skipStatement();
                else
                    no = substatement();
            }
        } else {
            yes = substatement();
            if (take("else")) {
                if (immediate && !is("{"))
                    error("else of if consteval requires a compound statement");
                no = substatement();
            }
        }
        leave();
        auto ifNode = ctx.make(N::If, loc, nullptr, {cond, yes, no});
        return init ? ctx.make(N::Block, loc, nullptr, {init, ifNode}) : ifNode;
    }
    if (take("for")) return forLoop(loc);
    if (take("while")) {
        need("(");
        auto cond = condition();
        need(")");
        ++loops;
        auto body = substatement();
        --loops;
        return ctx.make(N::While, loc, nullptr, {cond, body});
    }
    if (take("do")) {
        ++loops;
        auto body = substatement();
        --loops;
        need("while");
        need("(");
        auto cond = condition();
        need(")");
        need(";");
        return ctx.make(N::Do, loc, nullptr, {cond, body});
    }
    if (take("switch")) {
        need("(");
        auto value = expression();
        need(")");
        if (!value->type->integral() && value->type->k != K::Enum)
            diagnostic(loc, "switch condition must be integral or enum");
        ++switches;
        auto body = substatement();
        --switches;
        return ctx.make(N::Switch, loc, nullptr, {value, body});
    }
    if (is("case") || is("default")) {
        bool fallback = pop().is("default");
        if (!switches) diagnostic(loc, "case outside a switch");
        uint64_t value = fallback ? 0 : constant(ctx, expression(2));
        need(":");
        attributes();
        auto child = is("}") ? empty(loc) : statement();
        auto n = ctx.make(N::Case, loc, nullptr, {child}, fallback ? "default" : "case");
        n->bits = value;
        return n;
    }
    if (take("break")) {
        if (!loops && !switches) diagnostic(loc, "break outside a loop or switch");
        need(";");
        return ctx.make(N::Break, loc);
    }
    if (take("continue")) {
        if (!loops) diagnostic(loc, "continue outside a loop");
        need(";");
        return ctx.make(N::Continue, loc);
    }
    if (take("goto")) {
        auto label = identifier();
        need(";");
        return ctx.make(N::Goto, loc, nullptr, {}, label.text);
    }
    if (peek().id() && is(":", 1)) {
        string label = identifier().text;
        need(":");
        return ctx.make(N::Label, loc, nullptr, {is("}") ? empty(loc) : statement()}, label);
    }
    if (is("static_assert")) {
        staticAssert();
        return empty(loc);
    }
    if (is("using")) {
        usingDecl();
        return empty(loc);
    }
    if (declStart()) return declaration(false);
    auto e = expression();
    need(";");
    if (!e->type) diagnostic(loc, "unresolved expression");
    return e;
}
Expr Parser::forLoop(Loc loc) {
    need("(");
    push();
    Expr init = nullptr, cond = nullptr, step = nullptr, binding = nullptr;
    auto declareTemp = [&](string name, Ty t, Expr value) {
        auto var = ctx.variable(name, t, loc, Storage::Local);
        var->init = value;
        auto decl = ctx.make(N::Decl, loc, nullptr, {value});
        decl->var = var;
        return decl;
    };
    bool range = false;
    if (declStart()) {
        size_t save = pos;
        int nesting = 0;
        for (size_t i = pos; i < tokens.size(); ++i) {
            if (tokens[i].is("(") || tokens[i].is("[")) ++nesting;
            if (tokens[i].is(")") || tokens[i].is("]")) --nesting;
            if (nesting < 0 || tokens[i].is(";")) break;
            if (!nesting && tokens[i].is(":")) {
                range = true;
                break;
            }
        }
        if (range) {
            Spec spec;
            auto base = specifiers(spec);
            auto beginDecl = pos;
            Declarator d;
            Tokens names;
            d.type = pointerOps(base);
            if (is("["))
                names = bindingNames();
            else {
                pos = beginDecl;
                d = declarator(base);
            }
            need(":");
            auto source = expression();
            auto type = source->type;
            if (!type || !type->aggregate()) diagnostic(loc, "range must be an array or class");
            auto variable = declareTemp(".range", ty.ref(type, true), source);
            auto seq = ctx.use(variable->var, loc);
            Expr begin, end;
            if (type->array()) {
                begin = decay(seq);
                end = binary("+", begin, literal(loc, type->count), loc);
            } else {
                begin = call(member(seq, "begin", loc, false), {}, loc);
                end = call(member(seq, "end", loc, false), {}, loc);
            }
            auto it = declareTemp(".begin", ty.decay(begin->type), begin);
            auto stop = declareTemp(".end", ty.decay(end->type), end);
            init = ctx.make(N::Block, loc, nullptr, {variable, it, stop}, "declarations");
            auto iterator = ctx.use(it->var, loc);
            cond = boolean(binary("!=", iterator, ctx.use(stop->var, loc), loc));
            step = unary("++", iterator, loc);
            auto element = unary("*", iterator, loc);
            if (!names.empty())
                binding = decompose(names, d.type, spec, element, false);
            else {
                Ty deduced = deduce(d.type, element, loc);
                binding = declareTemp(d.name, deduced, initialize(deduced, element));
                declare(binding->var);
            }
        } else {
            pos = save;
            init = declaration(false);
        }
    } else if (!take(";")) {
        init = expression();
        need(";");
    }
    if (!range) {
        if (!is(";")) cond = condition();
        need(";");
        if (!is(")")) step = expression();
    }
    need(")");
    ++loops;
    push();
    auto body = statement();
    leave();
    --loops;
    if (binding)
        body = ctx.make(N::Block, body->loc, nullptr, {binding, body});
    else if (body->kind != N::Block)
        body = ctx.make(N::Block, body->loc, nullptr, {body});
    leave();
    return ctx.make(N::For, loc, nullptr, {init, cond, step, body});
}
} // namespace cf::front
