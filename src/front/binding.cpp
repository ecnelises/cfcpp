#include "front/parser.hpp"

namespace cf::front {
Tokens Parser::bindingNames() {
    need("[");
    Tokens names;
    bool hasPack = false;
    do {
        bool pack = take("...");
        if (pack) {
            since(26, peek().loc, "structured binding pack");
            if (hasPack) diagnostic(peek().loc, "multiple packs in binding list", "E.binding.pack");
            hasPack = true;
        }
        names.push_back(identifier());
        if (pack) names.back().text = "..." + names.back().text;
        if (is("[") && is("[", 1)) {
            since(26, peek().loc, "attributes on structured binding identifiers");
            attributes();
        }
    } while (take(","));
    need("]");
    return names;
}
Expr Parser::decompose(const Tokens& names, Ty pattern, const Spec& spec, Expr init, bool global) {
    auto loc = names.front().loc;
    if (spec.constant) since(26, loc, "constexpr structured binding");
    if (!init->type || !(pattern->k == K::Auto || (pattern->ref() && pattern->elem->k == K::Auto)))
        diagnostic(loc, "expected auto, auto& or auto&& in a structured binding", "E.binding");
    // The initializer is evaluated once to create the exposition-only object
    // e. Lookup of a binding designates one of its subobjects directly.
    auto type = init->type->array() && !pattern->ref()
                    ? ty.qualify(init->type, pattern->isConst, pattern->isVolatile)
                    : deduce(pattern, init, loc);
    if (spec.constant && !type->ref()) type = ty.qualify(type, true);
    auto storage = global || spec.isStatic ? Storage::Global : Storage::Local;
    string internal = ".Lcf.binding." + to_string(ctx.unique++);
    auto holder = ctx.variable(internal, type, loc, storage);
    holder->init = type->array() ? init : initialize(type, init);
    holder->constant = spec.constant;
    holder->blockStatic = spec.isStatic && !global;
    if (storage == Storage::Global) {
        holder->isStatic = true;
        holder->symbol = internal;
    }
    if (storage == Storage::Global || spec.constant) staticInitialize(ctx, *holder, spec.constant);
    auto object = ctx.use(holder, loc);
    auto t = object->type;
    // [dcl.struct.bind] selects the tuple protocol only when the complete
    // specialization of tuple_size<E> has a member named value. Form the
    // template-id in an isolated scope to avoid collisions with user names.
    auto indexToken = [&](size_t i) {
        return Token{Kind::Number, to_string(i) + (ctx.opt.target.longSize() == 8 ? "UL" : "ULL"),
                     loc};
    };
    auto trait = [&](string name, int index = -1) {
        Tokens arguments{{Kind::Punct, "<", loc}};
        if (index >= 0) {
            arguments.push_back(indexToken(index));
            arguments.push_back({Kind::Punct, ",", loc});
        }
        arguments.push_back({Kind::Id, "__cf_binding_type", loc});
        arguments.push_back({Kind::Punct, ">", loc});
        Parser inst(ctx, std::move(arguments));
        inst.templateDepth = templateDepth;
        inst.scopes.back().names["__cf_binding_type"] = t;
        return inst.templateType("::std::" + name, loc);
    };
    bool tuple = false;
    size_t count = 0;
    Vars fields;
    if (t->object() && ctx.generic.contains("std::tuple_size")) {
        auto size = trait("tuple_size");
        if (size->object() && !size->incomplete() && memberOwner(size->record, "value", loc)) {
            tuple = true;
            auto value = named("::" + size->name + "::value", loc);
            if (!value->type || !value->type->integral())
                diagnostic(loc, "tuple_size::value must be an integral constant", "E.binding.size");
            count = constant(ctx, value);
            if (count > 100000)
                diagnostic(loc, "invalid or excessive tuple_size::value", "E.binding.size");
        }
    }
    if (!tuple) {
        if (t->array())
            count = t->count;
        else {
            if (!t->object() || t->record->isUnion || !t->record->complete)
                diagnostic(loc, "cannot decompose '" + t->name + "'", "E.binding");
            auto collect = [&](auto&& visit, Record* r) -> void {
                for (auto base : r->bases)
                    visit(visit, base->type->record);
                if (r->fields.size() == r->bases.size()) return;
                if (!fields.empty())
                    diagnostic(loc, "members of a decomposition must belong to a single class",
                               "E.binding.base");
                for (auto f : r->fields)
                    if (!f->isBase) fields.push_back(f);
            };
            collect(collect, t->record);
            count = fields.size();
        }
    }
    Tokens expanded;
    bool hasPack = false;
    for (auto id : names) {
        if (!id.text.starts_with("...")) {
            expanded.push_back(id);
            continue;
        }
        hasPack = true;
        if (names.size() - 1 > count)
            diagnostic(id.loc, "too many non-pack bindings", "E.binding.arity");
        auto base = id.text.substr(3);
        auto& elements = scopes.back().packs[base];
        size_t n = count - (names.size() - 1);
        for (size_t j = 0; j < n; ++j) {
            id.text = "__cf_binding_" + base + "_" + to_string(j);
            expanded.push_back(id);
            elements.push_back(id.text);
        }
    }
    if (count != expanded.size())
        diagnostic(loc,
                   "binding list has " + to_string(names.size()) + " names for " +
                       to_string(count) + " elements",
                   "E.binding.arity");
    Args declarations;
    auto addDecl = [&](Variable* v) {
        if (global) return;
        auto decl = ctx.make(N::Decl, v->loc, nullptr, {v->init});
        decl->var = v;
        declarations.push_back(decl);
    };
    addDecl(holder);
    auto get = [&](size_t i, const Loc& where) {
        // Only member templates with a leading constant parameter take
        // precedence over ADL. There is no ordinary unqualified lookup.
        Parser accessor(ctx, {});
        accessor.templateDepth = templateDepth;
        Expr target = nullptr;
        if (auto r = memberOwner(t->record, "get", where)) {
            auto name = r->name + "::get";
            if (ctx.generic.contains(name)) {
                for (auto def : ctx.generic.at(name)) {
                    if (def->record || def->variable || def->alias || def->params.empty() ||
                        def->params.front().type)
                        continue;
                    target = accessor.member(object, "get", where, false);
                    break;
                }
            }
        }
        if (!target) {
            auto scope = scopeOf(t->plain->name);
            while (ctx.names.contains(scope) && ctx.names.at(scope)->object())
                scope = scopeOf(scope);
            string name = scope.empty() ? "get" : scope + "::get";
            if (!ctx.generic.contains(name))
                diagnostic(where, "no associated get template for '" + t->name + "'",
                           "E.binding.get");
            target = ctx.make(N::Function, where, nullptr, {}, name);
        }
        accessor.explicitTemplateArgs[target] = {{indexToken(i)}};
        return accessor.call(target, target->children.empty() ? Args{object} : Args{}, where);
    };
    if (tuple && type->k != K::Ref) {
        object->lvalue = false;
        object->xvalue = true;
    }
    for (size_t i = 0; i < count; ++i) {
        auto& id = expanded[i];
        Ty declared = nullptr;
        Expr element = nullptr;
        if (tuple) {
            auto result = get(i, id.loc);
            auto alias = trait("tuple_element", int(i));
            declared = lookupType("::" + alias->name + "::type");
            if (!declared) diagnostic(id.loc, "missing tuple_element::type", "E.binding.type");
            Ty slot =
                (result->lvalue || result->xvalue) ? ty.ref(declared, result->xvalue) : declared;
            // Materialize each initializer exactly once, in order. An accessor
            // can have observable side effects even for an unused name.
            auto hidden = ctx.variable(internal + "." + to_string(i), slot, id.loc, storage);
            hidden->init = initialize(slot, result);
            hidden->constant = spec.constant;
            hidden->blockStatic = holder->blockStatic;
            if (storage == Storage::Global) {
                hidden->isStatic = true;
                hidden->symbol = hidden->name;
                staticInitialize(ctx, *hidden, spec.constant);
            }
            addDecl(hidden);
            element = ctx.use(hidden, id.loc);
        } else {
            auto field = t->array() ? nullptr : fields[i];
            element = field ? member(object, field->name, id.loc, false)
                            : deref(binary("+", object, literal(id.loc, i), id.loc), id.loc);
            declared = field && field->type->ref() ? field->type : element->type;
        }
        auto v = ctx.variable(global ? qualify(id.text) : id.text, declared, id.loc,
                              global ? Storage::Global : Storage::Local);
        v->binding = element;
        v->constant = spec.constant;
        declare(v);
    }
    if (hasPack) expandPacks();
    if (global) return empty(loc);
    if (declarations.size() == 1) return declarations.front();
    return ctx.make(N::Block, loc, nullptr, std::move(declarations), "declarations");
}
} // namespace cf::front
