#include "front/character.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <climits>
#include <functional>

namespace cf::front {
// [dcl.init] Default-initialization of an ordinary scalar leaves its
// storage alone. Value-initialization supplies the zeroing step only when
// the selected default constructor is not user-provided.
Expr Parser::default_initialize(Ty type, const Loc &loc, bool zero) {
  Depth guard(*this);
  complete_class(type, loc);
  if (!zero && type->is_const &&
      !const_default_constructible(type, ctx.opt.dialect.year))
    diagnostic(loc,
               "const object of type '" + type->name +
                   "' requires an initializer",
               "E.init.const");
  if (type->array()) {
    // Value-initialization of an array value-initializes each element.
    // A user-provided element constructor must not observe a blanket fill.
    auto element = default_initialize(type->elem, loc, zero);
    if (!element)
      return nullptr;
    auto result = ctx.make(N::Init, loc, type, {}, "default");
    if (element) {
      result->children.push_back(element);
      result->bits = type->count;
    }
    return result;
  }
  if (!type->object()) {
    if (type->ref())
      diagnostic(loc, "reference must have an initializer");
    return zero ? ctx.literal(loc, type, 0) : nullptr;
  }
  auto &r = *type->record;
  auto name = r.name + "::" + unqualified(r.name);
  auto set = functions(name, {}, loc);
  if (!set.empty() || ctx.generic.contains(name)) {
    auto f = resolve(set, {}, nullptr, loc, name);
    auto result = invoke(f, {}, nullptr, loc);
    if (zero && f->defaulted)
      result->bits = 1;
    return result;
  }
  if (r.default_ctor.deleted)
    diagnostic(loc,
               "use of deleted default constructor for '" + type->name + "'",
               "E.ctor.deleted");
  request_destruction(r, loc, false);
  auto result = ctx.make(N::Init, loc, type, {}, zero ? "value" : "default");
  // An implicit default constructor initializes subobjects in the
  // class's access context, including protected direct base constructors.
  Parser body(ctx, {});
  body.owner = &r;
  body.ns = scope_of(r.name);
  body.template_depth = template_depth;
  body.unevaluated = unevaluated;
  for (auto f : r.fields) {
    if (r.abstract && f->is_virtual_base) {
      result->children.push_back(nullptr);
      continue;
    }
    if (r.is_union && !f->has_initializer())
      continue;
    body.initializing_base = f->is_base ? f->type->record : nullptr;
    auto init = f->has_initializer()
                    ? body.default_at(body.member_default(f), r.loc, r.name)
                    : body.default_initialize(f->type, loc);
    if (r.is_union)
      result->var = f;
    result->children.push_back(init);
  }
  return result;
}

Expr Parser::direct_list(Ty type, Expr value) {
  // [dcl.init.list] A single scalar may directly initialize an enum
  // with a fixed base. Check narrowing on the underlying type first.
  if (type->k == K::Enum && type->fixed_base && value->children.size() == 1 &&
      value->text != "designated") {
    auto v = value->arg();
    if (v->type && v->type->scalar() && v->type->plain != type->plain &&
        rank(v, type->elem) < 99)
      return convert(initialize(type->elem, v, true), type, true);
  }
  return initialize(type, value, true);
}
Expr Parser::initialize(Ty type, Expr value, bool list_init) {
  Depth guard(*this);
  if (!value)
    return nullptr;
  auto loc = value->loc;
  complete_class(type, loc);
  if (value->kind == N::Init && !value->type) {
    auto &args = value->children;
    if (type->ref()) {
      auto target = type->elem;
      if (args.size() == 1 && value->text != "designated") {
        auto arg = args.front();
        auto source = arg->type;
        if (value->text == "direct") {
          if (source && source->object())
            if (auto conversion = conversion_function(arg, type, true))
              arg = invoke(conversion, {}, arg, arg->loc);
          return convert(arg, type);
        }
        // [dcl.init.list] A single reference-related element binds
        // directly. Otherwise copy-list-initialize a result object, so
        // aggregate initialization, narrowing and explicit constructors
        // obey the same rules as an ordinary copy-list-initialization.
        if (source && (source->plain == target->plain ||
                       (target->array() && !target->count && source->array() &&
                        target->elem->plain == source->elem->plain) ||
                       (source->object() && target->object() &&
                        source->record->offset_to(target->record, false) >= 0)))
          return convert(arg, type);
      }
      if (target->array() && !target->count) {
        if (args.empty())
          diagnostic(loc, "cannot deduce array bound from an empty initializer",
                     "E.type.array");
        target = ty.array(target->elem, int(args.size()), loc);
      }
      return convert(convert(value, target), type);
    }
    if (value->text == "designated") {
      if (!type->object() || !type->record->complete ||
          !type->record->aggregate())
        diagnostic(loc, "designated initialization requires an aggregate class",
                   "E.init.designator");
      auto &r = *type->record;
      // [dcl.init.aggr] Potential invocation is checked at the use site.
      for (auto field : r.fields)
        if (!field->anonymous_union)
          require_destructor(field->type, loc);
      if (r.is_union && args.size() != 1)
        diagnostic(loc, "only one member of a union can be initialized",
                   "E.init.designator");
      Args members;
      size_t next = 0;
      for (auto field : r.fields) {
        Expr init = nullptr;
        if (next < args.size() && args[next]->text == field->name)
          init = args[next++]->arg();
        else if (next < args.size() && field->anonymous_union &&
                 field->type->record->field(args[next]->text))
          init = ctx.make(N::Init, loc, nullptr, {args[next++]}, "designated");
        if (r.is_union) {
          if (!init)
            continue;
          auto n = ctx.make(N::Init, loc, type,
                            {initialize(field->type, init, true)});
          n->var = field;
          return n;
        }
        // [dcl.init.aggr] A default member initializer has already
        // initialized the field's type in the enclosing class context.
        // Substitution of the use location does not re-initialize it.
        if (!init && field->has_initializer()) {
          members.push_back(member_default(field, loc));
          continue;
        }
        if (!init && field->type->ref())
          diagnostic(loc, "uninitialized reference member");
        if (!init)
          init = ctx.make(N::Init, loc);
        members.push_back(initialize(field->type, init, true));
      }
      if (next < args.size())
        diagnostic(args[next]->loc,
                   "unknown, duplicate, or out-of-order designator '" +
                       args[next]->text + "'",
                   "E.init.designator");
      return ctx.make(N::Init, loc, type, std::move(members));
    }
    if (type->object()) {
      auto &r = *type->record;
      if (!r.complete)
        diagnostic(loc, "initializer for incomplete class '" + r.name + "'");
      if (r.name.starts_with("std::initializer_list<") &&
          r.fields.size() == 2 && r.fields[0]->type->ptr()) {
        if (args.size() == 1 && args.front()->type &&
            args.front()->type->plain == type->plain)
          return args.front();
        // [dcl.init.list] A nonempty backing array owns its elements.
        auto element = r.fields[0]->type->elem;
        if (!args.empty()) {
          complete_class(element, loc);
          require_destructor(element, loc);
        }
        Args items;
        for (auto child : args)
          items.push_back(initialize(element, child, true));
        return ctx.make(N::Init, loc, type, std::move(items),
                        "initializer_list");
      }
      auto name = r.name + "::" + unqualified(r.name);
      auto constructors = candidates(name);
      if (!constructors.empty() || ctx.generic.contains(name)) {
        // [over.match.list] In phase one the *entire* braced list is
        // the sole argument. If it cannot initialize any initializer_list
        // parameter, retry with the clauses as separate arguments.
        bool has_default = std::ranges::any_of(constructors, [](auto ctor) {
          return ctor->params.empty() || ctor->params[0]->has_initializer();
        });
        if (list_init && (!args.empty() || !has_default)) {
          auto list_ctors = functions(name, {value}, loc);
          auto target = [](Function *ctor) {
            auto type = ctor->params[0]->type;
            return type->ref() ? type->elem->plain : type->plain;
          };
          std::erase_if(list_ctors, [&](auto ctor) {
            return ctor->params.empty() ||
                   (ctor->params.size() > 1 &&
                    !ctor->params[1]->has_initializer()) ||
                   !target(ctor)->name.starts_with("std::initializer_list<") ||
                   rank(value, ctor->params[0]->type) >= 99;
          });
          if (!list_ctors.empty()) {
            auto selected = resolve(list_ctors, {value}, nullptr, loc, name);
            auto list = initialize(target(selected), value, true);
            return invoke(selected, {list}, nullptr, loc);
          }
        }
        return construct(type, args, loc);
      }
      if (value->text == "direct")
        if (auto method = direct_conversion(type, args, {}))
          return construct(type, {invoke(method, {}, args[0], loc)}, loc);
      if (args.size() == 1 && args[0]->type &&
          args[0]->type->plain == type->plain)
        return initialize(type, args[0]);
      if (!r.aggregate()) {
        if (!args.empty())
          diagnostic(loc, "class '" + type->name + "' is not an aggregate",
                     "E.init.aggregate");
        return default_initialize(type, loc, true);
      }
      // [dcl.init.aggr] Potential invocation is checked at the use site.
      for (auto field : r.fields)
        if (!field->anonymous_union)
          require_destructor(field->type, loc);
      if (r.is_union && args.empty())
        for (auto field : r.fields)
          if (field->has_initializer()) {
            auto result =
                ctx.make(N::Init, loc, type, {member_default(field, loc)});
            result->var = field;
            return result;
          }
      size_t max =
          r.is_union ? std::min<size_t>(r.fields.size(), 1) : r.fields.size();
      // Appertainment of initializer clauses descends into aggregate
      // subobjects when the braces of a nested list have been elided.
      size_t consumed = 0;
      std::function<Expr(Ty)> clause = [&](Ty target) -> Expr {
        if (consumed == args.size())
          return nullptr;
        auto next = args[consumed];
        bool nested = target->aggregate() && next->kind != N::Init &&
                      !(character_array(target) && next->kind == N::String) &&
                      !(next->type && target->plain == next->type->plain);
        if (nested && target->object() &&
            (!candidates(target->record->name +
                         "::" + unqualified(target->record->name))
                  .empty() ||
             target->record->fields.empty()))
          nested = false;
        if (!nested) {
          ++consumed;
          return next;
        }
        Args group;
        size_t n = target->array() ? size_t(target->count)
                                   : target->record->fields.size();
        for (size_t i = 0; i < n && consumed < args.size(); ++i)
          group.push_back(clause(target->array()
                                     ? target->elem
                                     : target->record->fields[i]->type));
        return ctx.make(N::Init, next->loc, nullptr, std::move(group));
      };
      Args members;
      for (size_t i = 0; i < max; ++i) {
        auto f = r.fields[i];
        Expr init = clause(f->type);
        if (!init && f->has_initializer()) {
          members.push_back(member_default(f, loc));
          continue;
        }
        if (!init && f->type->ref())
          diagnostic(loc, "missing initializer for reference member '" +
                              f->name + "'");
        if (!init)
          init = ctx.make(N::Init, loc);
        members.push_back(initialize(f->type, init, list_init));
      }
      if (consumed < args.size())
        diagnostic(loc, "too many initializers for '" + type->name + "'");
      return ctx.make(N::Init, loc, type, std::move(members));
    }
    if (type->array()) {
      if (character_array(type) && args.size() == 1 &&
          args.front()->kind == N::String)
        return initialize(type, args.front(), true);
      if (args.size() > size_t(type->count))
        diagnostic(loc, "too many array elements");
      Args elements;
      for (auto arg : args)
        elements.push_back(initialize(type->elem, arg, list_init));
      auto result = ctx.make(N::Init, loc, type, std::move(elements));
      auto missing = type->count - int(args.size());
      if (missing && type->elem->aggregate()) {
        auto tail = initialize(type->elem, ctx.make(N::Init, loc), true);
        result->children.push_back(tail);
        result->bits = missing;
      }
      return result;
    }
    if (args.empty())
      return ctx.literal(loc, type, 0);
    if (args.size() != 1)
      diagnostic(loc, "excess elements in scalar initializer");
    return initialize(type, args.front(), list_init);
  }
  if (type->array()) {
    if (value->kind != N::String)
      diagnostic(loc, "array initialization requires a braced list or string");
    if (!string_compatible(type, value->type, ctx.opt.dialect.year))
      diagnostic(loc, "string literal has incompatible character type",
                 "E.init.string");
    if (value->type->count > type->count)
      diagnostic(loc, "string is too long for the destination array");
    return value;
  }
  if (list_init && value->type && value->type->plain != type->plain &&
      value->type->number() && type->number()) {
    auto from = value->type;
    if (from->k == K::Enum)
      from = from->elem;
    bool narrowing = false;
    if (from->real() && !type->real())
      narrowing = true;
    else if ((from->integral() && type->real()) ||
             (from->real() && type->real() && from->rank() > type->rank()) ||
             (from->integral() && type->integral() &&
              (from->size() > type->size() ||
               (ir::sign(from->ir_type()) != ir::sign(type->ir_type()) &&
                (ir::sign(from->ir_type()) || from->size() >= type->size())) ||
               type->k == K::Bool))) {
      auto c = try_constant(ctx, value);
      narrowing = true;
      if (c) {
        auto v =
            ir::evaluate(ir::Cast, from->ir_type(), type->ir_type(), c->bits);
        if (v) {
          auto back =
              ir::evaluate(ir::Cast, type->ir_type(), from->ir_type(), *v);
          narrowing = !back || *back != c->bits;
          if (from->integral() && type->integral() &&
              ir::sign(from->ir_type()) != ir::sign(type->ir_type()) &&
              (ir::sign(from->ir_type()) ? int64_t(c->bits) < 0
                                         : int64_t(*v) < 0))
            narrowing = true;
        }
      }
    }
    // [dcl.init.list] Since N4950 the width of the source
    // bit-field can make the conversion non-narrowing.
    if (narrowing && ctx.opt.dialect.year >= 23 && type->integral() &&
        from->integral()) {
      auto field = value->bit_field();
      if (field && field->bit_width < from->size() * 8) {
        int width = field->value_bits();
        bool source_signed = ir::sign(from->ir_type());
        bool target_signed = ir::sign(type->ir_type());
        int target_bits = type->k == K::Bool ? 1 : type->size() * 8;
        if ((!source_signed || target_signed) &&
            width - int(source_signed) <= target_bits - int(target_signed))
          narrowing = false;
      }
    }
    if (narrowing)
      diagnostic(loc,
                 "narrowing conversion from '" + from->name + "' to '" +
                     type->name + "'",
                 "E.init.narrowing");
  }
  if (list_init && type->k == K::Bool && value->type &&
      (value->type->ptr() || value->type->member() || value->type->array() ||
       value->type->k == K::Fn))
    diagnostic(loc, "narrowing pointer conversion", "E.init.narrowing");
  auto result = convert(value, type);
  if (type->object() && (result->lvalue || result->xvalue)) {
    auto plan = implicit_transfer(type, result->xvalue, result->type->is_const);
    if (plan.bind_copy) {
      if (plan.deleted)
        diagnostic(loc,
                   "no non-explicit constructor for copy-initialization of '" +
                       type->name + "'",
                   "E.init.explicit");
      result = ctx.make(N::Cast, loc, ty.qualify(type->plain, true), {result},
                        "reference");
      result->lvalue = true;
    }
    prepare_transfer(type, false, result->xvalue, result->type->is_const, loc);
  }
  return result;
}
Expr Parser::initializer(Ty type, bool direct) {
  auto loc = peek().loc;
  if (is("{"))
    return direct_list(type, braced());
  if (direct && take("(")) {
    auto args = list(")");
    if (type->object())
      return construct(type, std::move(args), loc);
    // Parenthesized member initializers use direct initialization,
    // including explicit conversions to the declared reference type.
    return initialize(
        type, ctx.make(N::Init, loc, nullptr, std::move(args), "direct"),
        false);
  }
  return initialize(type, expression(2));
}
} // namespace cf::front
