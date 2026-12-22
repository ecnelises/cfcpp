#include "front/parser.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
Ty Parser::specifiers(Spec& spec, bool allowDefinition) {
    Depth guard(*this);
    bool c = false, v = false, sg = false, us = false;
    int longs = 0, shorts = 0;
    Ty t = nullptr;
    auto loc = peek().loc;
    for (;;) {
        attributes();
        if (take("const")) {
            c = true;
            continue;
        }
        if (take("volatile")) {
            v = true;
            continue;
        }
        if (take("constexpr")) {
            spec.constant = true;
            continue;
        }
        if (take("consteval")) {
            spec.immediate = true;
            continue;
        }
        if (take("constinit")) {
            spec.init = true;
            continue;
        }
        if (take("extern")) {
            spec.external = true;
            continue;
        }
        if (take("inline")) {
            spec.inlineDecl = true;
            continue;
        }
        if (take("virtual")) {
            spec.isVirtual = true;
            continue;
        }
        if (take("static")) {
            spec.isStatic = true;
            continue;
        }
        if (take("mutable")) {
            spec.mutableField = true;
            continue;
        }
        if (take("friend")) {
            spec.friendDecl = true;
            continue;
        }
        if (take("explicit")) {
            spec.explicitCtor = true;
            if (take("(")) {
                spec.explicitCtor = constant(ctx, expression());
                need(")");
            }
            continue;
        }
        if (take("alignas")) {
            need("(");
            uint64_t align = typeStart() ? typeId()->align() : constant(ctx, expression());
            if (align && (!std::has_single_bit(align) || align > 16))
                diagnostic(loc, "unsupported alignment");
            spec.align = std::max(spec.align, int(align));
            need(")");
            continue;
        }
        if (take("signed")) {
            if (sg) error("duplicate signed specifier");
            sg = true;
            continue;
        }
        if (take("unsigned")) {
            if (us) error("duplicate unsigned specifier");
            us = true;
            continue;
        }
        if (take("long")) {
            ++longs;
            continue;
        }
        if (take("short")) {
            ++shorts;
            continue;
        }
        if (t) break;
        if (is("int") || is("char") || is("double")) {
            t = ty.builtins.at(pop().text);
            continue;
        }
        if (sg || us || longs || shorts) break;
        if (is("struct") || is("class") || is("union")) {
            t = record(allowDefinition);
            continue;
        }
        if (is("enum")) {
            t = enumeration(allowDefinition);
            continue;
        }
        if (is("__builtin_cfcpp_type")) {
            t = transform();
            continue;
        }
        if (take("decltype")) {
            need("(");
            if (take("auto"))
                t = ty.decltypeAuto;
            else {
                ++unevaluated;
                Expr e = expression();
                --unevaluated;
                if (!e->parenthesized && (e->kind == N::Name || e->kind == N::Field))
                    t = e->var->type;
                else if (e->lvalue || e->xvalue)
                    t = ty.ref(e->type, e->xvalue);
                else
                    t = e->type;
            }
            need(")");
            continue;
        }
        if (auto it = ty.builtins.find(peek().text); it != ty.builtins.end()) {
            t = it->second;
            ++pos;
            continue;
        }
        take("typename");
        auto where = peek().loc;
        if (!peek().id() && !is("::")) error("expected a type");
        string name = qualifiedId();
        t = is("<") ? templateType(name, where) : lookupType(name);
        if (!t)
            for (auto& path : paths(name))
                if (ctx.generic.contains(path)) {
                    for (auto spec : ctx.generic.at(path))
                        if (spec->record) {
                            t = ty.add({K::Deduced, path});
                            t->deduction = spec;
                            break;
                        }
                    if (t) break;
                }
        if (!t) diagnostic(where, "unknown type '" + name + "'", "E.lookup.type");
    }
    if (!t) t = ty[K::Int];
    if ((us && sg) || longs > 2 || shorts > 1 || (longs && shorts))
        diagnostic(loc, "conflicting type specifiers");
    if (sg || us || longs || shorts) {
        if (t->k == K::Double && longs == 1 && !us && !sg && !shorts)
            t = ty[K::LongDouble];
        else if (t->k == K::Char && !longs && !shorts)
            t = ty[us ? K::UChar : K::SChar];
        else if (t->k == K::Int) {
            t = ty[longs == 2 ? K::LLong : longs ? K::Long : shorts ? K::Short : K::Int];
            if (us) t = ty.unsignedOf(t);
        } else
            diagnostic(loc, "invalid specifiers for '" + t->name + "'");
    }
    if (spec.immediate && spec.constant)
        diagnostic(loc, "consteval and constexpr cannot be combined");
    if (spec.isStatic && spec.external) diagnostic(loc, "static and extern cannot be combined");
    return ty.qualify(t, c, v);
}
Ty Parser::pointerOps(Ty t) {
    while (is("*") || is("&") || is("&&")) {
        auto op = pop();
        if (op.is("*")) {
            if (t->ref()) diagnostic(op.loc, "pointer to reference");
            t = ty.ptr(t);
            attributes();
            while (is("const") || is("volatile")) {
                bool c = pop().is("const");
                t = ty.qualify(t, c, !c);
            }
        } else {
            if (t->k == K::Void) diagnostic(op.loc, "reference to void");
            t = ty.ref(t, op.is("&&"));
        }
    }
    return t;
}
Ty Parser::typeId() {
    Spec spec;
    Ty t = specifiers(spec);
    return declarator(t, false, true).type;
}
Vars Parser::parameters(bool& variadic) {
    Vars params;
    if (take(")")) return params;
    if (is("void") && is(")", 1)) {
        pos += 2;
        return params;
    }
    bool defaults = false;
    for (;;) {
        if (take("...")) {
            variadic = true;
            need(")");
            break;
        }
        Spec spec;
        Ty base = specifiers(spec);
        auto d = declarator(base, true);
        if (d.type->k == K::Void) diagnostic(d.loc, "parameter cannot have type void");
        if (d.type->array() || d.type->k == K::Fn) d.type = ty.decay(d.type);
        auto v = ctx.variable(d.name, d.type, d.loc, Storage::Parameter);
        if (take("=")) {
            v->init = initialize(v->type, is("{") ? braced() : expression(2));
            defaults = true;
        } else if (defaults)
            diagnostic(d.loc, "missing default argument after parameter with default");
        params.push_back(v);
        if (take(")")) break;
        if (!is("...")) need(",");
    }
    return params;
}
Declarator Parser::declarator(Ty base, bool parameter, bool abstract) {
    Depth guard(*this);
    Declarator d;
    d.loc = peek().loc;
    d.type = pointerOps(base);
    bool paren = is("(") && (is("*", 1) || is("&", 1) || is("&&", 1));
    size_t open = pos;
    if (paren)
        group("(", ")");
    else if (!abstract && (peek().id() || is("::"))) {
        d.loc = peek().loc;
        d.name = qualifiedId(true);
    } else if (!abstract && !parameter)
        error("expected a declarator");
    attributes();
    vector<int> bounds;
    while (take("[")) {
        if (take("]"))
            bounds.push_back(0);
        else {
            auto n = constant(ctx, expression());
            if (n == 0 || n > INT_MAX)
                diagnostic(d.loc, "array bound must be positive and representable");
            bounds.push_back(int(n));
            need("]");
        }
        attributes();
    }
    for (auto it = bounds.rbegin(); it != bounds.rend(); ++it)
        d.type = ty.array(d.type, *it, d.loc);
    if (is("(")) {
        ++pos;
        if (paren || abstract || is(")") || is("...") || typeStart()) {
            d.function = true;
            d.params = parameters(d.variadic);
            if (abstract || parameter || paren) {
                Types params;
                for (auto v : d.params)
                    params.push_back(v->type->plain);
                d.type = ty.function(d.type, params, d.variadic);
                d.function = false;
            }
        } else
            --pos;
    }
    if (paren) {
        size_t resume = pos;
        pos = open + 1;
        d = declarator(d.type, parameter, abstract);
        need(")");
        pos = resume;
    }
    return d;
}
Ty Parser::deduce(Ty pattern, Expr init, const Loc& loc) {
    if (pattern->k == K::Deduced) return deduceClass(pattern, init, loc);
    if (pattern->placeholder() && pattern != ty.decltypeAuto &&
        ((pattern->k == K::Auto ? pattern : pattern->elem)->plain == ty.decltypeAuto))
        diagnostic(loc, "decltype(auto) must be the entire declared type", "E.deduction.decltype");
    if (pattern == ty.decltypeAuto) {
        if (!init || !init->type)
            diagnostic(loc, "decltype(auto) requires an expression", "E.deduction.decltype");
        if (!init->parenthesized && (init->kind == N::Name || init->kind == N::Field))
            return init->var->type;
        return init->lvalue || init->xvalue ? ty.ref(init->type, init->xvalue) : init->type;
    }
    if (pattern->k == K::Auto) {
        if (!init || !init->type || init->type->k == K::Void)
            diagnostic(loc, "cannot deduce auto without a typed initializer");
        return ty.qualify(ty.decay(init->type), pattern->isConst, pattern->isVolatile);
    }
    if (pattern->ref() && pattern->elem->k == K::Auto) {
        if (!init || !init->type) diagnostic(loc, "cannot deduce reference type");
        auto t = ty.qualify(init->type, pattern->elem->isConst, pattern->elem->isVolatile);
        return ty.ref(t, pattern->k == K::RRef && !init->lvalue);
    }
    if (pattern->ptr() && pattern->elem->k == K::Auto) {
        if (!init || !init->type || !ty.decay(init->type)->ptr())
            diagnostic(loc, "pointer required to deduce auto*");
        auto t = ty.decay(init->type)->elem;
        return ty.qualify(ty.ptr(ty.qualify(t, pattern->elem->isConst, pattern->elem->isVolatile)),
                          pattern->isConst, pattern->isVolatile);
    }
    return pattern;
}
} // namespace cf::front
