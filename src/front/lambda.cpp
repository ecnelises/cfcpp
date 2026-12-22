#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Expr Parser::lambda() {
    Depth depthGuard(*this);
    auto start = need("[");
    string id = "__lambda_" + to_string(ctx.unique++);
    auto& closure = ctx.records.emplace_back(qualify(id), start.loc);
    closure.lambda = true;
    closure.type = ty.add({K::Record, closure.name});
    closure.type->record = &closure;
    Args values;
    auto capture = [&](const Token& name, Ty t, Expr e) {
        if (closure.field(name.text))
            diagnostic(name.loc, "duplicate lambda capture '" + name.text + "'",
                       "E.lambda.capture");
        auto field = ctx.variable(name.text, t, name.loc, Storage::Field);
        int align = t->ref() ? 8 : t->align();
        field->offset = int(alignUp(closure.size, align));
        closure.size = field->offset + (t->ref() ? 8 : t->size());
        closure.align = std::max(closure.align, align);
        closure.fields.push_back(field);
        values.push_back(e);
    };
    auto captureThis = [&](Token t, bool copy) {
        if (!self) diagnostic(t.loc, "invalid capture of 'this'", "E.lambda.capture");
        t.text = "__cf_host";
        Expr host = ctx.use(self, t.loc);
        if (owner && owner->lambda) {
            if (!owner->field(t.text)) diagnostic(t.loc, "'this' is not captured by outer lambda");
            host = named(t.text, t.loc);
            if (!host->type->ptr()) host = address(host, t.loc);
        }
        if (copy) host = deref(host, t.loc);
        capture(t, host->type->plain, host);
    };
    auto ordinary = [&](Token t, bool ref) {
        auto v = lookup(t.text);
        if (!v || (v->storage != Storage::Local && v->storage != Storage::Parameter &&
                   !(owner && owner->lambda && v->storage == Storage::Field)))
            diagnostic(t.loc, "'" + t.text + "' is not a capturable variable", "E.lambda.capture");
        auto e = named(t.text, t.loc);
        capture(t, ref ? ty.ref(e->type) : e->type, e);
    };

    bool hasCapture = !is("]");
    closure.captureless = !hasCapture;
    char mode = 0;
    if (take("="))
        mode = '=';
    else if (is("&") && (is(",", 1) || is("]", 1))) {
        pop();
        mode = '&';
    }
    if (mode && !fn)
        diagnostic(start.loc, "nonlocal lambda cannot have a capture-default", "E.lambda.capture");
    if (!is("]")) {
        if (mode) need(",");
        do {
            if (is("this") || (is("*") && is("this", 1))) {
                bool copy = take("*");
                captureThis(pop(), copy);
                continue;
            }
            bool ref = take("&");
            auto name = identifier();
            if (is("=") || is("{") || is("(")) {
                Expr init;
                if (take("="))
                    init = is("{") ? braced() : expression(2);
                else if (is("{"))
                    init = braced();
                else {
                    need("(");
                    init = expression(2);
                    need(")");
                }
                if (init->kind == N::Init && !init->type) {
                    if (init->children.size() != 1)
                        diagnostic(name.loc, "expected one initializer for capture");
                    init = init->arg();
                }
                auto type = ref ? ty.ref(init->type) : ty.decay(init->type);
                capture(name, type, initialize(type, init));
            } else {
                if (mode == (ref ? '&' : '='))
                    diagnostic(name.loc, "redundant capture with this capture-default",
                               "E.lambda.capture");
                ordinary(name, ref);
            }
        } while (take(","));
    }
    need("]");

    Template def;
    def.name = closure.name + "::operator()";
    def.loc = start.loc;
    def.owner = &closure;
    def.scope = ns;
    if (is("<")) templateParameters(def);
    auto loc = start.loc;
    attributes();
    Tokens parameters;
    if (is("("))
        parameters = group("(", ")");
    else if (!is("{"))
        since(23, loc, "lambda specifiers without a parameter clause");
    for (auto& t : parameters)
        if (t.is("auto")) {
            t.text = "__lambda_type_" + to_string(def.params.size());
            def.params.push_back({t.text});
        }
    bool isMutable = false, isStatic = false, immediate = false;
    while (is("constexpr") || is("mutable") || is("consteval") || is("static")) {
        if (take("mutable"))
            isMutable = true;
        else if (take("consteval"))
            immediate = true;
        else if (take("static")) {
            since(23, loc, "static lambda");
            isStatic = true;
        } else
            pop();
    }
    if (isStatic && (isMutable || hasCapture))
        diagnostic(loc, "static lambda cannot be mutable or have captures", "E.lambda.capture");
    size_t begin = pos;
    while (!is("{")) {
        if (is("("))
            group("(", ")");
        else
            pop();
    }
    Tokens qualifiers(tokens.begin() + begin, tokens.begin() + pos);
    auto body = group("{", "}", true);
    if (mode) {
        for (size_t i = 1; i < body.size(); ++i) {
            auto& t = body[i];
            if (!t.id() || closure.field(t.text) || body[i - 1].is(".") || body[i - 1].is("->") ||
                body[i - 1].is("::"))
                continue;
            if (std::ranges::any_of(parameters, [&](const Token& p) { return p.text == t.text; }))
                continue;
            auto v = lookup(t.text);
            if (v && (v->storage == Storage::Local || v->storage == Storage::Parameter ||
                      (owner && owner->lambda && v->storage == Storage::Field)))
                ordinary(t, mode == '&');
            else if (!closure.field("__cf_host") &&
                     (t.is("this") || (v && v->storage == Storage::Field) ||
                      (owner && ctx.overloads.contains(owner->name + "::" + t.text))))
                captureThis(t, false);
        }
    }
    closure.size = int(alignUp(std::max(1, closure.size), closure.align));
    closure.complete = true;

    // Keep the defining scope's type aliases and template bindings. Ordinary
    // automatic variables are only reachable through the closure's fields.
    def.environment = scopes;
    for (auto& scope : def.environment) {
        std::erase_if(scope.vars, [&](auto& item) {
            auto v = item.second;
            return closure.field(item.first) || v->storage == Storage::Parameter ||
                   v->storage == Storage::Local || v->storage == Storage::Field;
        });
    }
    auto& dst = def.body;
    auto word = [&](string s) { dst.push_back({Kind::Id, std::move(s), loc}); };
    auto punct = [&](string s) { dst.push_back({Kind::Punct, std::move(s), loc}); };
    if (isStatic) word("static");
    word(immediate ? "consteval" : "constexpr");
    word("auto");
    word("operator()");
    punct("(");
    dst.insert(dst.end(), parameters.begin(), parameters.end());
    punct(")");
    if (!isStatic && !isMutable) word("const");
    dst.insert(dst.end(), qualifiers.begin(), qualifiers.end());
    dst.insert(dst.end(), body.begin(), body.end());
    if (!def.params.empty()) {
        auto& saved = ctx.templates.emplace_back(std::move(def));
        ctx.generic[saved.name].push_back(&saved);
    } else {
        Parser p(ctx, std::move(def.body));
        p.ns = ns;
        p.owner = &closure;
        p.templateDepth = templateDepth;
        p.scopes = std::move(def.environment);
        p.translationUnit();
    }
    auto e = ctx.make(N::Init, loc, closure.type, std::move(values), "lambda");
    e->bits = hasCapture;
    return e;
}
Expr Parser::lambdaPointer(Expr e, Ty dest) {
    auto rec = e->type->record;
    auto name = rec->name + "::operator()";
    auto signature = dest->elem;
    Overloads choices;
    if (ctx.generic.contains(name)) {
        Args pattern;
        for (auto t : signature->params) {
            auto arg = ctx.make(N::Literal, e->loc, t->ref() ? t->elem : t);
            arg->lvalue = t->k == K::Ref;
            arg->xvalue = t->k == K::RRef;
            pattern.push_back(arg);
        }
        choices = specialize(name, {}, pattern, e->loc);
    } else
        choices = rec->methods;
    Function* fn = nullptr;
    for (auto f : choices)
        if (f->type(ty) == signature) {
            if (fn) diagnostic(e->loc, "ambiguous lambda-to-function conversion");
            fn = f;
        }
    if (!fn || !rec->captureless)
        diagnostic(e->loc, "cannot convert lambda to '" + dest->name + "'", "E.lambda.convert");
    if (!fn->conversion && fn->method()) {
        // The closure's non-static call operator has an implicit object
        // parameter. A conversion thunk provides an empty object for it.
        auto& stub = ctx.functions.emplace_back();
        stub.name = stub.symbol = ".Lcf.invoke." + to_string(ctx.unique++);
        stub.loc = e->loc;
        stub.local = stub.defined = true;
        stub.constant = fn->constant;
        stub.result = fn->result;
        Args args;
        for (auto t : signature->params) {
            auto param = ctx.variable("", t, e->loc, Storage::Parameter);
            stub.params.push_back(param);
            auto arg = ctx.use(param, e->loc);
            if (t->k == K::RRef) arg = convert(arg, t, true);
            args.push_back(arg);
        }
        auto object = ctx.make(N::Init, e->loc, rec->type, {}, "lambda");
        auto result = invoke(fn, std::move(args), object, e->loc);
        stub.body = ctx.make(N::Return, e->loc, nullptr, {result});
        fn->conversion = &stub;
    }
    auto target = fn->method() ? fn->conversion : fn;
    auto func = ctx.make(N::Function, e->loc, signature, {}, target->name);
    func->fn = target;
    auto pointer = address(func, e->loc);
    // Preserve evaluation of the source expression, even if the object is empty.
    if (e->kind == N::Init || e->kind == N::Name) return pointer;
    return ctx.make(N::Binary, e->loc, dest, {e, pointer}, ",");
}
} // namespace cf::front
