#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Tokens Parser::binding_names() {
  need("[");
  Tokens names;
  bool has_pack = false;
  do {
    bool pack = take("...");
    if (pack) {
      since(26, peek().loc, "structured binding pack");
      if (has_pack)
        diagnostic(peek().loc, "multiple packs in binding list",
                   "E.binding.pack");
      has_pack = true;
    }
    names.push_back(identifier());
    if (pack)
      names.back().text = "..." + names.back().text;
    if (is("[") && is("[", 1)) {
      since(26, peek().loc, "attributes on structured binding identifiers");
      attributes();
    }
  } while (take(","));
  need("]");
  return names;
}
Expr Parser::decompose(const Tokens &names, Ty pattern, const Spec &spec,
                       Expr init, bool global, Vars *expansion,
                       BindingInit form) {
  auto loc = names.front().loc;
  if (spec.inline_decl || spec.immediate || spec.external || spec.friend_decl ||
      spec.mutable_field || spec.is_virtual || spec.explicit_ctor ||
      (spec.init && spec.constant))
    diagnostic(loc, "invalid specifier on structured binding",
               "E.binding.specifier");
  if (!spec.type_constraint.empty())
    diagnostic(loc, "structured binding cannot have a type-constraint",
               "E.binding.constraint");
  if (spec.constant)
    since(26, loc, "constexpr structured binding");
  if (spec.init) {
    since(26, loc, "constinit structured binding");
    if (!global && !spec.is_static)
      diagnostic(loc, "constinit requires static or thread storage duration",
                 "E.init.constinit");
  }
  if (!init->type || !(pattern->k == K::Auto ||
                       (pattern->ref() && pattern->elem->k == K::Auto)))
    diagnostic(loc, "expected auto, auto& or auto&& in a structured binding",
               "E.binding");
  if (init->type->array() && !init->type->count)
    diagnostic(loc, "cannot decompose an array of unknown bound",
               "E.binding.array");
  // The initializer is evaluated once to create the exposition-only object
  // e. Lookup of a binding designates one of its subobjects directly.
  auto type = init->type->array() && !pattern->ref()
                  ? ty.qualify(init->type->plain, pattern->is_const,
                               pattern->is_volatile)
                  : deduce(pattern, init, loc);
  if (spec.constant && !type->ref())
    type = ty.qualify(type, true);
  auto storage = global || spec.is_static ? Storage::Global : Storage::Local;
  string internal = ".Lcf.binding." + to_string(ctx.unique++);
  auto holder = ctx.variable(internal, type, loc, storage);
  holder->indeterminate = bool(spec.attrs.indeterminate);
  require_destructor(type, loc);
  if (type->array()) {
    // [dcl.struct.bind] Initialize each element from the corresponding
    // source element. Bind a single expression per dimension so bounds
    // do not multiply the number of AST nodes or duplicate side effects.
    auto array = [&](auto &&visit, Ty dest, Expr source) -> Expr {
      if (!dest->array())
        return form == BindingInit::Copy ? initialize(dest, source)
                                         : direct_paren(dest, {source}, loc);
      auto part = ctx.variable(internal + ".element", source->type->elem, loc,
                               Storage::Local);
      auto element = ctx.use(part, loc);
      element->lvalue = source->lvalue;
      element->xvalue = !source->lvalue;
      auto copy = visit(visit, dest->elem, element);
      auto result =
          ctx.make(N::Construct, loc, dest, {source, copy}, "array binding");
      result->var = part;
      return result;
    };
    holder->init = array(array, type, init);
  } else if (form == BindingInit::Direct)
    holder->init = direct_paren(type, {init}, loc);
  else if (form == BindingInit::List)
    holder->init = direct_list(type, ctx.make(N::Init, loc, nullptr, {init}));
  else
    holder->init = initialize(type, init);
  holder->constant = spec.constant;
  holder->thread_storage = spec.thread_storage;
  if (spec.align && spec.align < type->align())
    diagnostic(loc, "alignas weakens natural alignment");
  holder->alignment = spec.align;
  holder->block_static = spec.is_static && !global;
  if (storage == Storage::Global) {
    holder->is_static = true;
    holder->symbol = internal;
  }
  if (storage == Storage::Global || (spec.constant && !expansion))
    static_initialize(ctx, *holder, spec.constant || spec.init);
  auto object = ctx.use(holder, loc);
  auto t = object->type;
  complete_class(t, loc);
  // [dcl.struct.bind] selects the tuple protocol only when the complete
  // specialization of tuple_size<E> has a member named value. Form the
  // template-id in an isolated scope to avoid collisions with user names.
  auto index_token = [&](size_t i) {
    return Token{
        Kind::Number,
        to_string(i) + (ctx.opt.target.long_size() == 8 ? "UL" : "ULL"), loc};
  };
  auto trait = [&](string name, int index = -1) {
    Tokens arguments{{Kind::Punct, "<", loc}};
    if (index >= 0) {
      arguments.push_back(index_token(index));
      arguments.push_back({Kind::Punct, ",", loc});
    }
    arguments.push_back({Kind::Id, "__cf_binding_type", loc});
    arguments.push_back({Kind::Punct, ">", loc});
    Parser inst(ctx, std::move(arguments));
    inst.template_depth = template_depth;
    inst.scopes.back().names["__cf_binding_type"] = t;
    return inst.template_type("::std::" + name, loc);
  };
  bool tuple = false;
  size_t count = 0;
  Vars fields;
  if (t->object() && ctx.generic.contains("std::tuple_size")) {
    auto size = trait("tuple_size");
    if (size->object() && !size->incomplete() &&
        member_owner(size->record, "value", loc)) {
      tuple = true;
      // The binding count is a constant expression even in a type
      // requirement where calls to get<I> are unevaluated.
      auto saved = std::exchange(unevaluated, 0);
      auto value = named("::" + size->name + "::value", loc);
      unevaluated = saved;
      if (!value->type || !value->type->integral())
        diagnostic(loc, "tuple_size::value must be an integral constant",
                   "E.binding.size");
      count = constant(ctx, value);
      if (count > 100000)
        diagnostic(loc, "invalid or excessive tuple_size::value",
                   "E.binding.size");
    }
  }
  if (!tuple) {
    if (t->array())
      count = t->count;
    else {
      if (!t->object() || t->record->is_union || !t->record->complete)
        diagnostic(loc, "cannot decompose '" + t->name + "'", "E.binding");
      std::unordered_set<Record *> virtual_bases;
      auto collect = [&](auto &&visit, Record *r) -> void {
        for (auto base : r->bases)
          if (!base->is_virtual_base ||
              virtual_bases.insert(base->type->record).second)
            visit(visit, base->type->record);
        if (std::ranges::all_of(r->fields, &Variable::is_base))
          return;
        if (!fields.empty())
          diagnostic(loc,
                     "members of a decomposition must belong to a single class",
                     "E.binding.base");
        for (auto f : r->fields) {
          if (f->injects_members())
            diagnostic(loc,
                       "cannot decompose a class with an anonymous aggregate",
                       "E.binding.anonymous");
          if (!f->is_base)
            fields.push_back(f);
        }
      };
      collect(collect, t->record);
      count = fields.size();
    }
  }
  Tokens expanded;
  bool has_pack = false;
  for (auto id : names) {
    if (!id.text.starts_with("...")) {
      expanded.push_back(id);
      continue;
    }
    has_pack = true;
    if (!expansion && !template_depth && !(fn && fn->instantiated))
      diagnostic(id.loc, "structured binding pack requires a templated entity",
                 "E.binding.pack");
    if (names.size() - 1 > count)
      diagnostic(id.loc, "too many non-pack bindings", "E.binding.arity");
    auto base = id.text.substr(3);
    // A pack introduces a name even when there are no elements to
    // declare. Check it before introducing the individual bindings.
    if (!expansion) {
      check_redeclaration(base, id.loc);
      auto &scope = scopes.back();
      if (scope.vars.contains(base) || scope.names.contains(base) ||
          scope.block_functions.contains(base) ||
          scope.using_functions.contains(base))
        diagnostic(id.loc, "redefinition of '" + base + "'",
                   "E.decl.redefinition");
    }
    auto &elements = scopes.back().packs[base].names;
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
  auto add_decl = [&](Variable *v) {
    if (global)
      return;
    auto decl = ctx.make(N::Decl, v->loc, nullptr, {v->init});
    decl->var = v;
    declarations.push_back(decl);
  };
  add_decl(holder);
  auto get = [&](size_t i, const Loc &where) {
    // Only member templates with a leading constant parameter take
    // precedence over ADL. There is no ordinary unqualified lookup.
    Parser accessor(ctx, {});
    accessor.template_depth = template_depth;
    accessor.unevaluated = unevaluated;
    accessor.discarded_use = discarded_use;
    Expr target = nullptr;
    if (auto r = member_owner(t->record, "get", where)) {
      auto name = r->name + "::get";
      if (ctx.generic.contains(name)) {
        for (auto def : ctx.generic.at(name)) {
          if (def->record || def->variable || def->alias ||
              def->params.empty() || def->params.front().type)
            continue;
          target = accessor.member(object, "get", where, false);
          break;
        }
      }
    }
    if (!target) {
      vector<Tokens> explicit_list{{index_token(i)}};
      auto found =
          accessor.argument_lookup("get", {object}, where, &explicit_list);
      if (found.empty())
        diagnostic(where, "no associated get template for '" + t->name + "'",
                   "E.binding.get");
      auto chosen = accessor.resolve(found, {object}, nullptr, where, "get");
      return accessor.invoke(chosen, {object}, nullptr, where);
    }
    accessor.explicit_template_args[target] = {{index_token(i)}};
    return accessor.call(target, {}, where);
  };
  if (tuple && type->k != K::Ref) {
    object->lvalue = false;
    object->xvalue = true;
  }
  for (size_t i = 0; i < count; ++i) {
    auto &id = expanded[i];
    Ty declared = nullptr;
    Expr element = nullptr;
    if (tuple) {
      auto result = get(i, id.loc);
      auto alias = trait("tuple_element", int(i));
      declared = lookup_type("::" + alias->name + "::type");
      if (!declared)
        diagnostic(id.loc, "missing tuple_element::type", "E.binding.type");
      Ty slot = (result->lvalue || result->xvalue)
                    ? ty.ref(declared, result->xvalue)
                    : declared;
      // Materialize each initializer exactly once, in order. An accessor
      // can have observable side effects even for an unused name.
      auto hidden =
          ctx.variable(internal + "." + to_string(i), slot, id.loc, storage);
      require_destructor(slot, id.loc);
      hidden->init = initialize(slot, result);
      hidden->constant = spec.constant;
      hidden->thread_storage = spec.thread_storage;
      hidden->block_static = holder->block_static;
      if (storage == Storage::Global) {
        hidden->is_static = true;
        hidden->symbol = hidden->name;
      }
      if (storage == Storage::Global || (spec.constant && !expansion))
        static_initialize(ctx, *hidden, spec.constant || spec.init);
      add_decl(hidden);
      element = ctx.use(hidden, id.loc);
    } else {
      auto field = t->array() ? nullptr : fields[i];
      element = field ? project(object, field, id.loc, t->record)
                      : deref(binary("+", object, literal(id.loc, i), id.loc),
                              id.loc);
      declared = field && field->type->ref() ? field->type : element->type;
    }
    auto v = ctx.variable(global ? qualify(id.text) : id.text, declared, id.loc,
                          global ? Storage::Global : Storage::Local);
    v->binding = element;
    v->block_static = holder->block_static;
    v->thread_storage = spec.thread_storage;
    v->constant = spec.constant;
    declare(v);
    if (expansion)
      expansion->push_back(v);
  }
  if (has_pack && !expansion)
    expand_packs();
  if (global)
    return empty(loc);
  if (declarations.size() == 1)
    return declarations.front();
  return ctx.make(N::Block, loc, nullptr, std::move(declarations),
                  "declarations");
}
} // namespace cf::front
