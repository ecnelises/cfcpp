#include "front/parser.hpp"

namespace cf::front {
Tokens Parser::bindingNames() {
    need("[");
    Tokens names;
    do {
        names.push_back(identifier());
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
    if (t->object() && t->record->name.starts_with("std::array<") && t->record->field("__elems")) {
        object = member(object, "__elems", loc, false);
        t = object->type;
    }
    if (!t->array() && (!t->object() || t->record->isUnion || !t->record->complete))
        diagnostic(loc, "cannot decompose '" + t->name + "'", "E.binding");
    size_t count = t->array() ? size_t(t->count) : t->record->fields.size();
    if (count != names.size())
        diagnostic(loc,
                   "binding list has " + to_string(names.size()) + " names for " +
                       to_string(count) + " elements",
                   "E.binding.arity");
    for (size_t i = 0; i < count; ++i) {
        auto& id = names[i];
        auto field = t->array() ? nullptr : t->record->fields[i];
        auto element = field ? member(object, field->name, id.loc, false)
                             : deref(binary("+", object, literal(id.loc, i), id.loc), id.loc);
        Ty declared = field && field->type->ref() ? field->type : element->type;
        auto v = ctx.variable(global ? qualify(id.text) : id.text, declared, id.loc,
                              global ? Storage::Global : Storage::Local);
        v->binding = element;
        v->constant = spec.constant;
        declare(v);
    }
    if (global) return empty(loc);
    auto decl = ctx.make(N::Decl, loc, nullptr, {holder->init});
    decl->var = holder;
    return decl;
}
} // namespace cf::front
