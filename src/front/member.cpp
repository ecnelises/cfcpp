#include "front/layout.hpp"
#include "front/parser.hpp"
#include "front/union.hpp"
#include <algorithm>

namespace cf::front {
// A nested-name-specifier before '*' is part of a declarator, while a
// nested-name-specifier before an identifier can declare a class member.
bool Parser::starts_member_pointer(size_t index) const {
  if (is("::", index))
    ++index;
  if (is("template", index) && is("[:", index + 1)) {
    ++index;
    int depth = 1;
    ++index;
    while (pos + index < tokens.size() && depth > 0) {
      if (is("[:", index))
        ++depth;
      else if (is(":]", index))
        --depth;
      ++index;
    }
    if (is("<", index)) {
      int angles = 1;
      ++index;
      for (; angles > 0 && pos + index < tokens.size(); ++index) {
        auto &t = peek(index);
        if (t.is(";") || t.is("{") || t.is("}"))
          return false;
        angles += int(t.is("<")) - int(t.is(">")) - 2 * int(t.is(">>"));
      }
    }
    if (!is("::", index))
      return false;
    ++index;
    if (is("*", index))
      return true;
    if (is("template", index))
      ++index;
  } else if (is("[:", index)) {
    int depth = 1;
    ++index;
    while (pos + index < tokens.size() && depth > 0) {
      if (is("[:", index))
        ++depth;
      else if (is(":]", index))
        --depth;
      ++index;
    }
    if (!is("::", index))
      return false;
    ++index;
    if (is("*", index))
      return true;
    if (is("template", index))
      ++index;
  }
  while (peek(index).id()) {
    ++index;
    if (is("...", index) && is("[", index + 1)) {
      int depth = 1;
      index += 2;
      while (pos + index < tokens.size() && depth > 0) {
        if (is("[", index))
          ++depth;
        else if (is("]", index))
          --depth;
        ++index;
      }
    }
    if (is("<", index)) {
      int angles = 1;
      ++index;
      for (; angles > 0 && pos + index < tokens.size(); ++index) {
        auto &t = peek(index);
        if (t.is(";") || t.is("{") || t.is("}"))
          return false;
        angles += int(t.is("<")) - int(t.is(">")) - 2 * int(t.is(">>"));
      }
    }
    if (!is("::", index))
      return false;
    ++index;
    if (is("*", index))
      return true;
    if (is("template", index))
      ++index;
  }
  return false;
}

Ty Parser::member_address_type(const Function &function) const {
  auto signature =
      ty.signature(function.type(ty), function.is_const, function.is_volatile,
                   function.ref_qualifier, function.no_throw);
  return ty.member(function.owner, signature);
}

// [meta.member] The library supplies its by-value parameters here.
// Derive the admissible range from the class layout at instantiation.
// The actual pointers may still be chosen at run time.
Expr Parser::member_relationship(Loc loc, bool pair) {
  need("(");
  auto a = expression(2);
  Expr b = nullptr;
  if (pair) {
    need(",");
    b = expression(2);
  }
  need(")");
  auto owner = [&](Expr e) {
    if (!e->type || !e->type->member() || !e->type->record->complete)
      diagnostic(e->loc, "expected a pointer to a member of a complete class",
                 "E.member.trait");
    return e->type->record;
  };
  auto x = owner(a), y = b ? owner(b) : nullptr;
  auto no = [&] { return ctx.literal(loc, ty[K::Bool], 0); };
  if (a->type->member_function() || (b && b->type->member_function()) ||
      !standard_layout(x->type))
    return no();
  auto word = ty[K::ULLong];
  auto encoded = [&](Expr p) {
    auto value = ctx.make(N::Cast, loc, word, {p}, "member-encoding");
    return binary("&", value, ctx.literal(loc, word, displacement_mask), loc);
  };
  auto number = [&](uint64_t n) { return ctx.literal(loc, word, n); };
  if (!pair) {
    if (x->is_union)
      return binary("!=", encoded(a), number(0), loc);
    return binary("==", encoded(a), number(member_bias), loc);
  }
  auto limit = common_bits(x->type, y->type, ctx.opt.dialect) / 8;
  if (!limit ||
      !layout_compatible(a->type->elem, b->type->elem, ctx.opt.dialect))
    return no();
  // A null member pointer is zero. Unsigned subtraction also excludes
  // adjustments that would point before the common sequence.
  auto delta = binary("-", encoded(a), number(member_bias), loc);
  auto within = binary("<", delta, number(limit), loc);
  auto same = binary("==", encoded(a), encoded(b), loc);
  return binary("&&", within, same, loc);
}

// [support.types.layout] Walk the actual target layout without forming a
// pointer or evaluating an object, even for nested array designators.
Expr Parser::parse_offsetof(Loc loc) {
  need("(");
  auto type = type_id();
  need(",");
  uint64_t offset = 0;
  do {
    auto id = identifier();
    if (!type->object() || type->incomplete())
      diagnostic(id.loc, "offsetof requires a complete class type",
                 "E.offsetof.type");
    auto record = type->record;
    auto parent = member_owner(record, id.text, id.loc);
    auto field = parent ? lookup_field(parent, id.text, id.loc) : nullptr;
    if (!field || field->is_static || field->type->ref())
      diagnostic(id.loc, "offsetof requires a non-static data member",
                 "E.offsetof.field");
    require_access(*field, id.loc, record);
    if (field->is_bit_field())
      diagnostic(id.loc, "offsetof cannot select a bit-field",
                 "E.bitfield.address");
    int base = member_offset(record, parent, id.text);
    if (base < 0)
      diagnostic(id.loc, "ambiguous or inaccessible base member",
                 "E.class.conversion");
    if (auto holder = parent->anonymous_holder(id.text)) {
      require_access(*holder, id.loc, record);
      offset += holder->offset;
    }
    offset += base + field->offset;
    type = field->type;
    while (take("[")) {
      auto index = expression();
      need("]");
      if (!type->array() || !index->type ||
          !(index->type->integral() ||
            (index->type->k == K::Enum && !index->type->scoped)))
        diagnostic(index->loc, "invalid offsetof array designator",
                   "E.offsetof.index");
      auto n = constant(ctx, index);
      if (n >= uint64_t(type->count))
        diagnostic(index->loc, "offsetof array designator out of bounds",
                   "E.offsetof.index");
      type = type->elem;
      offset += n * type->size();
    }
  } while (take("."));
  need(")");
  return ctx.literal(loc, ty.size_type(), offset);
}

Expr Parser::member_address(Loc loc) {
  auto start = pos;
  auto name = qualified_id(true);
  auto id = unqualified(name);
  auto scope = scope_of(name);
  auto type = scope.empty() ? nullptr : lookup_type(scope);
  if (type && type->object()) {
    auto parent = member_owner(type->record, id, loc);
    if (parent) {
      auto key = parent->name + "::" + id;
      if (member_offset(type->record, parent, id) < 0)
        diagnostic(loc, "ambiguous or inaccessible base member",
                   "E.class.conversion");
      if (auto field = lookup_field(parent, id, loc)) {
        require_access(*field, loc, type->record);
        if (field->is_bit_field())
          diagnostic(loc, "cannot form a pointer to a bit-field",
                     "E.bitfield.address");
        if (field->type->ref())
          diagnostic(loc, "cannot form a pointer to a reference member",
                     "E.member.reference");
        auto e = ctx.make(N::MemberAddress, loc, ty.member(parent, field->type),
                          {}, key);
        e->var = field;
        // All union fields have offset zero. Preserve the ordinal so
        // applying a pointer to member can still check its lifetime.
        auto holder = parent->anonymous_holder(id);
        if (holder)
          require_access(*holder, loc, type->record);
        auto direct = holder ? holder : field;
        auto displacement = parent->is_union
                                ? std::ranges::find(parent->fields, direct) -
                                      parent->fields.begin()
                                : direct->offset;
        e->bits = member_bias + displacement;
        if (holder) {
          auto &fields = holder->type->record->fields;
          auto index = std::ranges::find(fields, field) - fields.begin();
          e->bits |= uint64_t(index + 1) << anonymous_shift;
        }
        return e;
      }
      // Cached specializations in the overload table never stand in for
      // the primary templates. The target supplies any missing arguments.
      if (visible_template(key, definition_epoch()) &&
          std::ranges::any_of(ctx.generic.at(key), [](auto def) {
            return def->kind() == TemplateKind::Function;
          })) {
        auto e = ctx.make(N::MemberAddress, loc, nullptr, {}, key);
        e->access_through = type->record;
        if (is("<")) {
          explicit_template_args[e] = template_args();
          if (explicit_address(e))
            if (auto selected = select_address(e))
              return resolved_address(e, selected);
        }
        return e;
      }
      auto set = candidates(key);
      if (!set.empty()) {
        std::erase_if(set, [&](Function *m) { return !eligible(m); });
        if (set.empty())
          diagnostic(loc, "no member satisfies the associated constraints",
                     "E.overload.none");
      }
      if (set.size() == 1 && set.front()->implicit_object()) {
        auto method = set.front();
        require_access(*method, loc, type->record);
        if (method->is_deleted)
          diagnostic(loc, method->deleted_diagnostic(key), "E.member.address");
        if (method->ctor || method->dtor)
          diagnostic(loc, "invalid address of a member function",
                     "E.member.address");
        is_noexcept(method);
        if (!unevaluated || method->result->placeholder())
          require_body(method, loc);
        auto e = ctx.make(N::MemberAddress, loc, member_address_type(*method),
                          {}, key);
        e->fn = method;
        return e;
      }
      if (set.size() > 1) {
        auto e = ctx.make(N::MemberAddress, loc, nullptr, {}, key);
        e->access_through = type->record;
        return e;
      }
    }
  }
  // Namespace members and static class members use ordinary address-of.
  pos = start;
  return nullptr;
}

// Only the selected address can require access, deletion checks or a
// function body. Trying a conversion for a losing overload is harmless.
Expr Parser::resolved_address(Expr expression, Function *function) {
  auto loc = expression->loc;
  if (function->implicit_object()) {
    require_access(*function, loc, expression->access_through);
    if (function->is_deleted)
      diagnostic(loc, function->deleted_diagnostic(expression->text),
                 "E.member.address");
    if (!unevaluated)
      require_body(function, loc);
    auto result =
        ctx.make(N::MemberAddress, loc, member_address_type(*function), {},
                 expression->text);
    result->fn = function;
    return result;
  }
  if (function->is_deleted)
    diagnostic(loc, function->deleted_diagnostic(function->name),
               "E.overload.deleted");
  auto result =
      ctx.make(N::Function, loc, function->type(ty), {}, function->name);
  result->fn = function;
  result->access_through = expression->access_through;
  result->lvalue = true;
  return expression->kind == N::Function ? result : address(result, loc);
}

std::optional<int> Parser::member_delta(Ty from, Ty to,
                                        bool explicit_cast) const {
  if (!from->member() || !to->member())
    return {};
  auto source = from->elem, target = to->elem;
  if (source != target) {
    if (from->member_function() && to->member_function()) {
      if (!source->no_throw || target->no_throw ||
          ty.signature(target, target->function_const,
                       target->function_volatile, target->function_ref,
                       true) != source)
        return {};
    } else if (source->plain != target->plain ||
               (source->is_const && !target->is_const) ||
               (source->is_volatile && !target->is_volatile))
      return {};
  }
  int delta = base_offset(to->record, from->record);
  if (delta >= 0 && !to->record->virtual_at(delta))
    return delta;
  if (explicit_cast) {
    delta = base_offset(from->record, to->record);
    if (delta >= 0 && !from->record->virtual_at(delta))
      return -delta;
  }
  return {};
}

Expr Parser::convert_member(Expr e, Ty to, bool explicit_cast) {
  if (e->type->plain == to->plain)
    return e;
  if (to->k == K::Bool && e->type->member())
    return ctx.make(N::Cast, e->loc, to->plain, {e}, "member-bool");
  if (to->member() && e->null_constant()) {
    auto result = ctx.literal(e->loc, to->plain, 0);
    // A nullptr_t expression can call a function or select a subobject.
    // Evaluate it once before supplying the null member representation.
    if (e->kind == N::Literal)
      return result;
    return ctx.make(N::Binary, e->loc, to->plain, {e, result}, ",");
  }
  auto delta = member_delta(e->type, to, explicit_cast);
  if (!delta)
    diagnostic(e->loc,
               "incompatible pointer-to-member conversion from '" +
                   e->type->name + "' to '" + to->name + "'",
               "E.member.conversion");
  auto result = ctx.make(N::Cast, e->loc, to->plain, {e}, "member-adjust");
  result->bits = *delta;
  return result;
}

Expr Parser::bind_member(Expr object, Expr pointer, bool arrow, Loc loc) {
  if (arrow)
    object = deref(object, loc);
  if (!object->type || !object->type->object() || !pointer->type ||
      !pointer->type->member())
    diagnostic(
        loc, "pointer-to-member operator requires a class and a member pointer",
        "E.member.operands");
  auto source = object->type;
  auto parent = pointer->type->record;
  complete_class(source, loc);
  int delta = base_offset(source->record, parent);
  if (delta < 0)
    diagnostic(
        loc,
        "member pointer names an unrelated, ambiguous or inaccessible base",
        "E.member.base");
  if (source->record != parent)
    object = base_cast(
        object, ty.qualify(parent->type, source->is_const, source->is_volatile),
        delta);
  auto member = pointer->type->elem;
  if (member->k == K::Fn) {
    if ((source->is_const && !member->function_const) ||
        (source->is_volatile && !member->function_volatile) ||
        (object->lvalue && member->function_ref == K::RRef) ||
        (!object->lvalue && member->function_ref == K::Ref &&
         (!member->function_const || member->function_volatile)))
      diagnostic(
          loc,
          "object does not satisfy the member function's cv/ref qualifiers",
          "E.member.qualifier");
    return ctx.make(N::MemberAccess, loc, member, {object, pointer},
                    arrow ? "->*" : ".*");
  }
  auto result =
      ctx.make(N::MemberAccess, loc,
               ty.qualify(member, source->is_const, source->is_volatile),
               {object, pointer}, arrow ? "->*" : ".*");
  result->lvalue = object->lvalue;
  result->xvalue = !result->lvalue;
  return result;
}
} // namespace cf::front
