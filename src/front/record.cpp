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
    // Install all signatures and definition contexts before parsing any
    // body. A class specialization does not instantiate every member.
    for (size_t i = pendingStart; i < deferred.size(); ++i) {
        auto& [func, body] = deferred[i];
        ctx.delayed.emplace(func, DelayedBody{std::move(body), scopes, ns, owner, templateDepth});
    }
    for (size_t i = pendingStart; i < deferred.size(); ++i) {
        auto f = deferred[i].first;
        bool copy = f->ctor && f->params.size() == 1 && f->params[0]->type->ref() &&
                    f->params[0]->type->elem->plain == r->type;
        // Vtable entries and implicit copy/destruction may first be used
        // during lowering, after the parser has left the class scope.
        if (!f->instantiated || f->isVirtual || f->dtor || copy) requireBody(f, f->loc);
    }
    deferred.resize(pendingStart);
    leave();
    owner = previous;
}
namespace {
bool fitsEnumerator(Ty type, uint64_t n, bool negative) {
    auto kind = type->irType();
    return ir::normalize(n, kind) == n && (ir::sign(kind) && int64_t(n) < 0) == negative;
}
} // namespace
Ty Parser::enumeration(bool define) {
    auto loc = need("enum").loc;
    bool scoped = take("class") || take("struct");
    attributes();
    bool named = peek().id();
    if (scoped && !named) diagnostic(loc, "scoped enumeration requires a name", "E.enum.name");
    string id = named ? identifier().text : "__anonymous_enum_" + to_string(ctx.unique++);
    string full = qualify(id);
    Ty base = ty[K::Int];
    bool explicitBase = take(":");
    if (explicitBase) {
        Spec spec;
        base = specifiers(spec)->plain;
        if (!base->integral())
            diagnostic(loc, "underlying enum type must be integral", "E.enum.base");
    }
    bool fixed = scoped || explicitBase;
    bool body = define && is("{");
    Ty t = lookupType(id);
    if (body && t && ((fn && !scopes.back().names.contains(id)) || (!fn && t->name != full)))
        t = nullptr;
    if (!t) {
        if (!body && !fixed)
            diagnostic(loc, "opaque enumeration needs a fixed underlying type", "E.enum.base");
        if (fn) full += ".__local." + to_string(ctx.unique++);
        t = ty.add({K::Enum, full, base->size(), base->align()});
        t->elem = base;
        t->scoped = scoped;
        alias(id, t, loc);
    }
    if (t->k != K::Enum) diagnostic(loc, "name is not an enumeration");
    if ((body || scoped || explicitBase) && (scoped != t->scoped || (fixed && base != t->elem)))
        diagnostic(loc, "inconsistent enumeration redeclaration", "E.enum.base");
    if (!body) return t;
    if (ctx.enumerators.contains(t))
        diagnostic(loc, "enumeration is already defined", "E.decl.redefinition");
    auto& members = ctx.enumerators[t];
    need("{");
    // Before the closing brace a fixed enumeration's enumerators have the
    // underlying type. Their names are visible even in a scoped enumeration.
    push();
    uint64_t previous = 0, largest = 0;
    int64_t smallest = 0;
    Ty pending = base;
    while (!take("}")) {
        auto item = identifier();
        attributes();
        uint64_t bits = 0;
        bool negative = false;
        if (take("=")) {
            auto init = expression(2);
            Ty type = init->type;
            if (!type || !(type->integral() || (type->k == K::Enum && !type->scoped)))
                diagnostic(item.loc, "expected an integral constant expression", "E.enum.init");
            bits = constant(ctx, init);
            negative = ir::sign(type->irType()) && int64_t(bits) < 0;
            if (!fixed) pending = type->k == K::Enum ? type->elem : type->plain;
        } else if (!members.empty()) {
            bool prevNegative = ir::sign(pending->irType()) && int64_t(previous) < 0;
            if (!prevNegative && previous == UINT64_MAX)
                diagnostic(item.loc, "no integer type represents the next enumerator",
                           "E.enum.range");
            bits = previous + 1;
            negative = prevNegative && bits != 0;
        }
        if (!fitsEnumerator(pending, bits, negative)) {
            if (fixed)
                diagnostic(item.loc, "enumerator outside underlying type range", "E.enum.range");
            for (auto k : {K::Int, K::UInt, K::Long, K::ULong, K::LLong, K::ULLong}) {
                if (fitsEnumerator(ty[k], bits, negative)) {
                    pending = ty[k];
                    break;
                }
            }
        }
        if (negative)
            smallest = std::min(smallest, int64_t(bits));
        else
            largest = std::max(largest, bits);
        previous = bits;
        auto v = ctx.variable(item.text, pending, item.loc, Storage::Enumerator);
        v->constant = true;
        v->folded = ctx.literal(item.loc, pending, bits);
        if (!ctx.globals.emplace(t->name + "::" + item.text, v).second)
            diagnostic(item.loc, "duplicate enumerator", "E.decl.redefinition");
        declare(v);
        members.push_back(v);
        if (take("}")) break;
        need(",");
    }
    leave();
    if (!fixed) {
        base = nullptr;
        for (auto k : {K::Int, K::UInt, K::Long, K::ULong, K::LLong, K::ULLong})
            if (fitsEnumerator(ty[k], largest, false) &&
                fitsEnumerator(ty[k], uint64_t(smallest), smallest < 0)) {
                base = ty[k];
                break;
            }
        if (!base) diagnostic(loc, "no integer type represents all enumerators", "E.enum.range");
        t->elem = base;
        t->bytes = base->size();
        t->alignment = base->align();
    }
    for (auto v : members) {
        v->type = t;
        v->folded = ctx.literal(v->loc, t, v->folded->bits);
        if (!scoped) {
            if (fn)
                declare(v);
            else if (!ctx.globals.emplace(qualify(v->name), v).second)
                diagnostic(v->loc, "redefinition of '" + v->name + "'", "E.decl.redefinition");
        }
    }
    return t;
}
} // namespace cf::front
