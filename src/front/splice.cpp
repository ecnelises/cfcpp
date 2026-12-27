#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
uint64_t Parser::splice() {
  auto loc = need("[:").loc;
  auto operand = expression(3);
  need(":]");
  if (!operand->type ||
      (operand->type->k != K::Info && !operand->type->object()))
    diagnostic(loc, "splice operand must be a reflection", "E.splice.operand");
  auto id = constant(ctx, convert(operand, ty[K::Info]));
  auto &r = reflections(ctx).get(id, loc);
  if (!id)
    diagnostic(loc, "a null reflection designates no construct",
               "E.splice.null");
  if (r.kind == Entity::Alias || r.kind == Entity::NamespaceAlias)
    return r.target;
  return id;
}

Ty Parser::splice_type() {
  auto loc = peek().loc;
  auto id = splice();
  auto &r = reflections(ctx).get(id, loc);
  if (r.represents_type())
    return r.type;
  if (r.kind == Entity::Template && (r.pattern->alias || r.pattern->record)) {
    if (is("<"))
      return template_type("::" + r.name, loc);
    if (auto it = ctx.generic.find(r.name); it != ctx.generic.end())
      for (auto t : it->second)
        if (t == r.pattern)
          return t->placeholder(ty);
  }
  diagnostic(loc, "splice does not designate a type", "E.splice.type");
}

Expr Parser::splice_expression(Expr object, bool arrow, bool address_of) {
  auto loc = peek().loc;
  bool templated = take("template");
  auto id = splice();
  auto &store = reflections(ctx);
  auto &r = store.get(id, loc);
  if (arrow)
    object = deref(arrow_pointer(object, loc), loc);
  auto finish = [&](Expr e) { return address_of ? unary("&", e, loc) : e; };
  auto construct_type = [&](Ty type) -> Expr {
    if (type->k == K::Deduced) {
      bool list_init = is("{");
      Expr init;
      if (list_init)
        init = braced();
      else {
        need("(");
        init = ctx.make(N::Init, loc, nullptr, list(")"), "direct");
      }
      type = deduce_class(type, init, loc);
      require_destructor(type, loc);
      return initialize(type, init, list_init);
    }
    require_destructor(type, loc);
    if (is("{"))
      return direct_list(type, braced());
    need("(");
    auto args = list(")");
    if (type->array())
      diagnostic(loc, "parenthesized type conversion to an array",
                 "E.type.array");
    if (type->object())
      return construct(type, args, loc);
    if (args.empty())
      return ctx.literal(loc, type, type->zero_bits());
    if (args.size() != 1)
      diagnostic(loc, "expected a single expression");
    return convert(args[0], type, Conversion::Explicit);
  };
  auto placeholder_for = [&](const Template *pattern) -> Ty {
    if (auto it = ctx.generic.find(pattern->name); it != ctx.generic.end())
      for (auto t : it->second)
        if (t == pattern)
          return t->placeholder(ty);
    return nullptr;
  };
  if (r.kind == Entity::Template && templated) {
    if (r.pattern->record || r.pattern->alias) {
      if (!object && !address_of && !is("<") && (is("{") || is("("))) {
        if (auto placeholder = placeholder_for(r.pattern))
          return construct_type(placeholder);
      }
      auto type = template_type("::" + r.name, loc);
      if (!object && !address_of && !is("::") && (is("{") || is("(")))
        return construct_type(type);
      if (type->object())
        complete_class(type, loc);
      need("::");
      take("template");
      auto key = qualified_id(true, nullptr, nullptr, nullptr, 0,
                              "::" + type->plain->name);
      if (object)
        return finish(member(object, key, loc, false));
      return finish(named(key, loc));
    }
    if (r.pattern->is_concept) {
      if (object)
        diagnostic(loc, "cannot splice a concept as a class member",
                   "E.splice.template");
      if (!is("<"))
        diagnostic(loc, "concept splice requires a template argument list",
                   "E.splice.template");
      auto site = peek().template_site;
      auto args = template_args();
      return finish(apply_variable(*r.pattern, loc, args, *this, site));
    }
    if (!r.pattern->constructor) {
      Expr e = object ? member(object, unqualified(r.name), loc, false)
                      : named("::" + r.name, loc);
      pinned_templates[e] = r.pattern;
      if (!explicit_template_args.contains(e) && is("<"))
        explicit_template_args[e] = template_args();
      return finish(e);
    }
  }
  if (templated)
    diagnostic(loc, "template splice requires a template", "E.splice.template");
  if (take("::")) {
    if (r.represents_type())
      complete_class(r.type, loc);
    else if (r.kind != Entity::Namespace)
      diagnostic(loc, "expected a class, enumeration or namespace as qualifier",
                 "E.splice.qualifier");
    take("template");
    string prefix = r.name.empty() ? "::" : "::" + r.name;
    auto key = qualified_id(true, nullptr, nullptr, nullptr, 0, prefix);
    if (object)
      return finish(member(object, key, loc, false));
    return finish(named(key, loc));
  }
  if (!object && !address_of && (is("{") || is("("))) {
    if (r.represents_type())
      return construct_type(r.type);
    if (r.kind == Entity::Template && (r.pattern->record || r.pattern->alias)) {
      if (auto placeholder = placeholder_for(r.pattern))
        return construct_type(placeholder);
    }
  }
  return reflected_expression(r, loc, object, address_of);
}

// A resolved argument and a splice must agree about lvalues, visible
// objects, and which declaration an overloaded function denotes.
Expr Parser::reflected_expression(const Reflection &r, const Loc &loc,
                                  Expr object, bool address_of) {
  auto finish = [&](Expr e) { return address_of ? unary("&", e, loc) : e; };
  if (object) {
    if (!object->type || !object->type->object() || !r.owner ||
        object->type->record->offset_to(r.owner, false) < 0)
      diagnostic(loc, "member does not belong to this object",
                 "E.splice.object");
    complete_class(object->type, loc);
  }
  if (r.kind == Entity::Field || r.kind == Entity::Base) {
    auto v = r.var;
    if (r.kind == Entity::Field && v->name.empty())
      diagnostic(loc, "cannot splice an unnamed bit-field",
                 "E.splice.expression");
    if (!object) {
      if (address_of && r.kind == Entity::Field) {
        if (v->is_bit_field())
          diagnostic(loc, "cannot form a pointer to a bit-field",
                     "E.bitfield.address");
        if (v->type->ref())
          diagnostic(loc, "cannot form a pointer to a reference member",
                     "E.member.reference");
        auto e = ctx.make(N::MemberAddress, loc, ty.member(r.owner, v->type),
                          {}, r.name);
        e->var = v;
        auto offset = r.owner->is_union
                          ? std::ranges::find(r.owner->fields, v) -
                                r.owner->fields.begin()
                          : v->offset;
        e->bits = e->type->member_bits(offset);
        return e;
      }
      if (!unevaluated)
        diagnostic(loc, "spliced member requires an object", "E.splice.object");
      return ctx.use(v, loc);
    }
    auto adjust = [&](Record *record) {
      auto delta = object->type->record->offset_to(record, false);
      if (delta < 0)
        diagnostic(loc, "ambiguous base subobject", "E.splice.object");
      auto target = ty.qualify(record->type, object->type->is_const,
                               object->type->is_volatile);
      return base_cast(object, target, delta);
    };
    if (object->type->record != r.owner)
      object = adjust(r.owner);
    if (r.kind == Entity::Base)
      return finish(adjust(v->type->record));
    auto t = v->type;
    if (t->ref())
      t = t->elem;
    else
      t = ty.qualify(t, object->type->is_const && !v->mutable_field,
                     object->type->is_volatile);
    auto e = ctx.make(N::Field, loc, t, {object}, v->name);
    e->var = v;
    e->lvalue = object->lvalue || v->type->ref();
    e->xvalue = !e->lvalue;
    return finish(e);
  }
  if (r.kind == Entity::Function && !r.fn->ctor && !r.fn->dtor) {
    auto f = reflections(ctx).materialize_implicit(r.fn);
    if (!object && address_of && f->implicit_object()) {
      if (f->is_deleted)
        diagnostic(loc, f->deleted_diagnostic(r.name), "E.member.address");
      if (!unevaluated)
        require_body(f, loc);
      auto result = ctx.make(N::MemberAddress, loc, ty.member(f->owner, r.type),
                             {}, r.name);
      result->fn = f;
      return result;
    }
    auto e = ctx.make(N::Function, loc, f->type(ty),
                      object ? Args{object} : Args{}, r.name);
    e->lvalue = true;
    e->fn = f;
    // Preserve the selected declaration through the call even if the
    // name now denotes a larger overload set.
    e->bits = 2;
    return finish(e);
  }
  if (r.kind == Entity::Binding || r.kind == Entity::Variable) {
    auto v = r.var;
    if (v->storage == Storage::Local || v->storage == Storage::Parameter ||
        v->block_static) {
      bool visible = false;
      for (auto &scope : scopes)
        for (auto &[name, item] : scope.vars)
          if (v == item)
            visible = true;
      if (!visible ||
          (fn && fn->owner && fn->owner->lambda && fn != r.fn && !unevaluated))
        diagnostic(loc, "spliced local is outside its scope", "E.splice.scope");
    }
    auto e = id_expression(require_static(v, loc), loc);
    if (object)
      e->children.push_back(object);
    return finish(e);
  }
  return finish(reflections(ctx).expression(r, loc));
}
} // namespace cf::front
