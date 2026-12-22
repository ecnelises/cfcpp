#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Ty Parser::record(bool define) {
    auto key = pop();
    attributes();
    string name = peek().id() ? qualifiedId() : "__anonymous_record_" + to_string(ctx.unique++);
    auto full = qualify(name);
    Ty t = lookupType(name);
    if (!t || ((is("{") || is("final")) && t->name != full)) {
        if (!define && name.contains("::")) diagnostic(key.loc, "unknown class '" + name + "'");
        auto& r = ctx.records.emplace_back(full, key.loc);
        t = ty.add({K::Record, full});
        t->record = &r;
        r.type = t;
        r.isUnion = key.is("union");
        r.isClass = key.is("class");
        if (fn)
            scopes.back().names[name] = t;
        else
            ctx.names[full] = t;
    }
    if (!t->object()) diagnostic(key.loc, "name is not a class type");
    if (take("final")) t->record->isFinal = true;
    if (take(":")) baseClause(t->record);
    if (is("{") && define) recordBody(t->record);
    return t;
}
void Parser::recordBody(Record* r) {
    if (r->complete) diagnostic(r->loc, "redefinition of class '" + r->name + "'");
    auto previous = owner;
    auto pendingStart = deferred.size();
    owner = r;
    need("{");
    push();
    while (!take("}")) {
        attributes();
        if (take(";")) continue;
        if (take("private") || take("protected") || take("public")) {
            need(":");
            continue;
        }
        if (is("static_assert")) {
            staticAssert();
            continue;
        }
        if (is("using")) {
            usingDecl();
            continue;
        }
        if (is("template")) {
            templateDecl();
            continue;
        }
        if (is("friend") && !is("class", 1)) {
            auto save = owner;
            owner = nullptr;
            declaration(true);
            owner = save;
            continue;
        }
        auto saved = pos;
        Spec spec;
        while (is("constexpr") || is("explicit") || is("inline") || is("consteval") ||
               is("virtual")) {
            if (take("constexpr"))
                spec.constant = true;
            else if (take("consteval"))
                spec.immediate = true;
            else if (take("virtual"))
                spec.isVirtual = true;
            else if (take("explicit"))
                spec.explicitCtor = true;
            else
                take("inline");
        }
        bool destructor = take("~");
        auto name = unqualified(r->name);
        auto simple = name.substr(0, name.find('<'));
        if ((is(simple) || is(name)) && is("(", 1)) {
            auto loc = pop().loc;
            need("(");
            Declarator d{ty[K::Void], destructor ? "~" + name : name, loc};
            d.params = parameters(d.variadic);
            function(d, spec, !destructor, destructor);
        } else if (is("operator") && peek(1).id()) {
            auto loc = pop().loc;
            Spec out;
            Ty result = pointerOps(specifiers(out));
            need("(");
            need(")");
            function({result, "operator " + result->name, loc}, spec);
        } else {
            pos = saved;
            declaration(true, true);
        }
    }
    r->layoutDispatch();
    r->size = int(alignUp(std::max(1, r->size), r->align));
    r->complete = true;
    for (size_t i = pendingStart; i < deferred.size(); ++i) {
        auto [func, body] = std::move(deferred[i]);
        Parser p(ctx, std::move(body));
        p.ns = ns;
        p.owner = owner;
        p.scopes = scopes;
        p.templateDepth = templateDepth;
        p.functionBody(func);
        if (!p.done()) p.error("trailing tokens after function definition");
    }
    deferred.resize(pendingStart);
    leave();
    owner = previous;
}
Ty Parser::enumeration(bool define) {
    auto loc = need("enum").loc;
    bool scoped = take("class") || take("struct");
    attributes();
    string id = peek().id() ? identifier().text : "__anonymous_enum_" + to_string(ctx.unique++);
    string full = qualify(id);
    Ty base = ty[K::Int];
    if (take(":")) {
        Spec spec;
        base = specifiers(spec);
        if (!base->integral()) diagnostic(loc, "underlying enum type must be integral");
    }
    Ty t = lookupType(id);
    if (!t) {
        t = ty.add({K::Enum, full, base->size(), base->align()});
        t->elem = base;
        t->scoped = scoped;
        alias(id, t, loc);
    }
    if (t->k != K::Enum) diagnostic(loc, "name is not an enumeration");
    if (define && take("{")) {
        uint64_t next = 0;
        while (!take("}")) {
            auto item = identifier();
            attributes();
            if (take("=")) next = constant(ctx, expression(2));
            auto v = ctx.variable(item.text, t, item.loc, Storage::Enumerator);
            v->constant = true;
            v->folded = ctx.literal(item.loc, t, next++);
            if (!ctx.globals.emplace(full + "::" + item.text, v).second)
                diagnostic(item.loc, "duplicate enumerator");
            if (!scoped) {
                if (fn)
                    declare(v);
                else
                    ctx.globals[qualify(item.text)] = v;
            }
            if (take("}")) break;
            need(",");
        }
    }
    return t;
}
} // namespace cf::front
