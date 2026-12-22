#include "front/parser.hpp"
#include <algorithm>
#include <climits>
#include <functional>

namespace cf::front {
Expr Parser::initialize(Ty type, Expr value, bool list_init) {
  Depth guard(*this);
  if (!value)
    return nullptr;
  auto loc = value->loc;
  if (value->kind == N::Init && !value->type) {
    auto &args = value->children;
    if (type->ref()) {
      if (args.size() == 1 && value->text != "designated" &&
          !type->elem->array()) {
        auto arg = args.front();
        if (value->text == "direct" && arg->type && arg->type->object())
          if (auto conversion = conversion_function(arg, type, true))
            arg = invoke(conversion, {}, arg, arg->loc);
        return convert(arg, type);
      }
      return convert(initialize(type->elem, value, true), type);
    }
    if (value->text == "designated") {
      if (!type->object() || !type->record->complete ||
          !candidates(type->record->name +
                      "::" + unqualified(type->record->name))
               .empty())
        diagnostic(loc, "designated initialization requires an aggregate class",
                   "E.init.designator");
      auto &r = *type->record;
      if (r.is_union && args.size() != 1)
        diagnostic(loc, "only one member of a union can be initialized",
                   "E.init.designator");
      Args members;
      size_t next = 0;
      for (auto field : r.fields) {
        Expr init = nullptr;
        if (next < args.size() && args[next]->text == field->name)
          init = args[next++]->arg();
        if (r.is_union) {
          if (!init)
            continue;
          auto n = ctx.make(N::Init, loc, type,
                            {initialize(field->type, init, true)});
          n->var = field;
          return n;
        }
        if (!init)
          init = field->init;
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
        Args items;
        for (auto child : args)
          items.push_back(initialize(r.fields[0]->type->elem, child, true));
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
          return ctor->params.empty() || ctor->params[0]->init;
        });
        if (list_init && (!args.empty() || !has_default)) {
          auto list_ctors = functions(name, {value}, loc);
          auto target = [](Function *ctor) {
            auto type = ctor->params[0]->type;
            return type->ref() ? type->elem->plain : type->plain;
          };
          std::erase_if(list_ctors, [&](auto ctor) {
            return ctor->params.empty() ||
                   (ctor->params.size() > 1 && !ctor->params[1]->init) ||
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
      if (args.size() == 1 && args[0]->type &&
          args[0]->type->plain == type->plain)
        return initialize(type, args[0]);
      if (r.is_union && args.empty())
        for (auto field : r.fields)
          if (field->init) {
            auto result = ctx.make(N::Init, loc, type, {field->init});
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
                      !(target->array() && next->kind == N::String) &&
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
        if (!init)
          init = f->init;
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
      if (args.size() == 1 && args.front()->kind == N::String)
        return initialize(type, args.front(), true);
      if (args.size() > size_t(type->count))
        diagnostic(loc, "too many array elements");
      Args elements;
      for (auto arg : args)
        elements.push_back(initialize(type->elem, arg, list_init));
      return ctx.make(N::Init, loc, type, std::move(elements));
    }
    if (args.empty())
      return ctx.literal(loc, type, 0);
    if (args.size() != 1)
      diagnostic(loc, "excess elements in scalar initializer");
    return initialize(type, args.front(), list_init);
  }
  if (type->array()) {
    if (value->kind != N::String ||
        value->type->elem->plain != type->elem->plain)
      diagnostic(loc, "array initialization requires a braced list or string");
    if (value->type->count > type->count)
      diagnostic(loc, "string is too long for the destination array");
    return value;
  }
  if (list_init && value->type && value->type->plain != type->plain &&
      value->type->number() && type->number()) {
    auto from = value->type;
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
    if (narrowing)
      diagnostic(loc,
                 "narrowing conversion from '" + from->name + "' to '" +
                     type->name + "'",
                 "E.init.narrowing");
  }
  if (list_init && type->k == K::Bool && value->type &&
      (value->type->ptr() || value->type->member()))
    diagnostic(loc, "narrowing pointer conversion", "E.init.narrowing");
  auto result = convert(value, type);
  if (type->object() && (result->lvalue || result->xvalue))
    prepare_transfer(type, false, result->xvalue, result->type->is_const, loc);
  return result;
}
Expr Parser::initializer(Ty type, bool direct) {
  auto loc = peek().loc;
  if (is("{"))
    return initialize(type, braced(), true);
  if (direct && take("(")) {
    auto args = list(")");
    if (type->object())
      return construct(type, std::move(args), loc);
    return initialize(type, ctx.make(N::Init, loc, nullptr, std::move(args)),
                      false);
  }
  return initialize(type, expression(2));
}
} // namespace cf::front
