#include "front/dispatch.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/union.hpp"
#include <algorithm>
#include <bit>
#include <numeric>

namespace cf::front {
// The general representation holds a code pointer, a signed this
// adjustment and a one-based virtual slot. Microsoft nonvirtual classes
// omit the slot. A single inheritance chain also omits the adjustment.
// Keep the code pointer intact for constant evaluation and relocations.
namespace {
constexpr int adjustment = 8;
constexpr int virtual_index = 12;
} // namespace

int Lower::member_value(Expr e) {
  if (!e->type->member_function())
    return b.literal(e->bits, e->type->ir_type());
  auto storage = allocate(e->type);
  int code = 0, slot = 0, delta = 0;
  if (e->fn && e->fn->is_virtual) {
    VirtualMember member(*e->fn);
    slot = member.slot;
    delta = member.adjustment;
    if (member.path)
      code = b.literal(member.path, ir::U64);
  } else if (e->fn)
    code = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->fn->symbol);
  b.emit(ir::Store, ir::Void, {storage, code ? code : b.literal(0, ir::Ptr)});
  if (e->type->size() > 8) {
    b.emit(ir::Store, ir::Void,
           {offset(storage, adjustment), b.literal(delta)});
    b.emit(ir::Store, ir::Void,
           {offset(storage, virtual_index), b.literal(slot)});
  }
  temps.push_back({storage, e->type, e});
  return storage;
}

int Lower::member_present(int p, Ty type) {
  if (!type->member_function())
    return b.emit(ir::Ne, ir::Bool,
                  {p, b.literal(type->zero_bits(), type->ir_type())});
  auto code = b.emit(ir::Load, ir::Ptr, {p});
  if (type->ms_member)
    return cast(code, ir::Ptr, ir::Bool);
  auto slot = b.emit(ir::Load, ir::I32, {offset(p, virtual_index)});
  return b.emit(ir::BitOr, ir::Bool,
                {cast(code, ir::Ptr, ir::Bool), cast(slot, ir::I32, ir::Bool)});
}

int Lower::member_equal(int lhs, int rhs, Ty type, bool negate) {
  auto compare = [&](int at, ir::Type kind) {
    auto left = b.emit(ir::Load, kind, {offset(lhs, at)});
    auto right = b.emit(ir::Load, kind, {offset(rhs, at)});
    return b.emit(negate ? ir::Ne : ir::Eq, ir::Bool, {left, right});
  };
  auto code = compare(0, ir::Ptr);
  if (type->size() == 8)
    return code;
  auto tail = compare(adjustment, type->ms_member ? ir::I32 : ir::I64);
  if (type->ms_member) {
    // A null member function pointer has no meaningful adjustment.
    auto present = member_present(lhs, type);
    tail = negate ? b.emit(ir::BitAnd, ir::Bool, {present, tail})
                  : b.emit(ir::BitOr, ir::Bool,
                           {b.emit(ir::Eq, ir::Bool,
                                   {present, b.literal(0, ir::Bool)}),
                            tail});
  }
  return b.emit(negate ? ir::BitOr : ir::BitAnd, ir::Bool, {code, tail});
}

// Layout traits compare biased offsets, even when one of the classes
// needs the general representation and the other uses a bare offset.
int Lower::member_encoding(int p, Ty type) {
  if (!type->ms_data_member())
    return p;
  auto delta = cast(p, ir::I32, ir::I64);
  auto biased =
      b.emit(ir::Add, ir::I64, {delta, b.literal(member_bias, ir::I64)});
  auto present = cast(member_present(p, type), ir::Bool, ir::I64);
  return b.emit(ir::Mul, ir::I64, {present, biased});
}

int Lower::member_relation(Expr e) {
  Ty first = e->arg()->type;
  Ty second = e->children.size() == 2 ? e->arg(1)->type : nullptr;
  int left = value(e->arg());
  int right = second ? value(e->arg(1)) : 0;
  b.loc = e->loc;
  // The checked representation carries an ordinal for union lifetime
  // diagnostics. Every non-null data member of a standard-layout union
  // is pointer-interconvertible, independent of that ordinal.
  if (!second && first->record->is_union && !first->member_function() &&
      standard_layout(first->record->type))
    return member_present(left, first);
  auto offsets = member_relation_offsets(first, second, ctx.opt.dialect);
  if (offsets.empty())
    return b.literal(0, ir::Bool);

  auto word = [&](int id, Ty type) {
    int bits = member_encoding(id, type);
    return b.emit(ir::BitAnd, ir::I64,
                  {bits, b.literal(displacement_mask, ir::I64)});
  };
  int lhs = word(left, first);
  // Only actual data members produce a biased displacement. Zero
  // denotes the null member pointer in this common representation.
  int match = 0;
  for (int offset : offsets) {
    int pos = b.literal(member_bias + offset, ir::I64);
    int equal = b.emit(ir::Eq, ir::Bool, {lhs, pos});
    match = match ? b.emit(ir::BitOr, ir::Bool, {match, equal}) : equal;
  }
  if (!second)
    return match;
  int same = b.emit(ir::Eq, ir::Bool, {lhs, word(right, second)});
  return b.emit(ir::BitAnd, ir::Bool, {match, same});
}

int Lower::member_adjust(int p, Ty from, Ty type, int64_t delta) {
  if (!delta && type->size() == from->size() &&
      type->ms_member == from->ms_member)
    return p;
  // A conversion of null must yield null even for a secondary base.
  if (!type->member_function()) {
    auto present = cast(member_present(p, from), ir::Bool, ir::I64);
    if (from->ms_data_member() && type->ms_data_member()) {
      auto amount =
          b.emit(ir::Mul, ir::I64, {present, b.literal(delta, ir::I64)});
      auto sum = b.emit(ir::Add, ir::I64, {cast(p, ir::I32, ir::I64), amount});
      return cast(sum, ir::I64, ir::I32);
    }
    auto word = member_encoding(p, from);
    auto amount =
        b.emit(ir::Mul, ir::I64, {present, b.literal(delta, ir::I64)});
    auto sum = b.emit(ir::Add, ir::I64, {word, amount});
    if (!type->ms_data_member())
      return sum;
    // Truncation removes the bias. Map a general null (zero) to -1.
    auto absent = b.emit(ir::Sub, ir::I64, {b.literal(1, ir::I64), present});
    return cast(b.emit(ir::Sub, ir::I64, {sum, absent}), ir::I64, ir::I32);
  }
  int result = allocate(type);
  // Even a zero adjustment can widen a single-inheritance pointer.
  b.emit(ir::Copy, ir::Void, {result, p}, std::min(type->size(), from->size()));
  if (type->size() > from->size())
    b.emit(ir::Store, ir::Void,
           {offset(result, adjustment), b.literal(0, ir::I64)});
  else if (from->ms_member && !type->ms_member)
    b.emit(ir::Store, ir::Void, {offset(result, virtual_index), b.literal(0)});
  if (delta && type->size() > 8) {
    auto present = cast(member_present(p, from), ir::Bool, ir::I32);
    auto amount = b.emit(ir::Mul, ir::I32, {present, b.literal(delta)});
    auto address = offset(result, adjustment);
    auto current = b.emit(ir::Load, ir::I32, {address});
    auto adjusted = b.emit(ir::Add, ir::I32, {current, amount});
    b.emit(ir::Store, ir::Void, {address, adjusted});
  }
  temps.push_back({result, type});
  return result;
}

int Lower::member_place(Expr e) {
  if (e->type->k == K::Fn)
    fail(e->loc, "bound member function must be called", "E.member.call");
  int base = place(e->arg());
  int encoded = value(e->arg(1));
  b.loc = e->loc;
  auto type = e->arg(1)->type;
  if (checked)
    b.emit(ir::Guard, ir::Void, {member_present(encoded, type)}, 6);
  int delta;
  if (type->ms_data_member())
    delta = cast(encoded, ir::I32, ir::I64);
  else {
    int word = b.emit(ir::BitAnd, ir::I64,
                      {encoded, b.literal(displacement_mask, ir::I64)});
    delta = b.emit(ir::Sub, ir::I64, {word, b.literal(member_bias, ir::I64)});
  }
  auto record = type->record;
  int raw = base;
  if (record->is_union && !record->has_anonymous_struct) {
    if (!checked)
      return base;
    describe_union(module, *record);
    raw = b.emit(ir::UnionField, ir::Ptr, {base, delta}, 0, 0, record->name);
  } else
    raw = b.emit(ir::Add, ir::Ptr, {base, delta});
  if (!checked)
    return raw;

  // A dynamically loaded member pointer can denote either an ordinary
  // field or any member of an anonymous union (including in a base).
  int alignment =
      std::min(std::gcd(record->align, record->size), e->type->align());
  if (alignment < e->type->align())
    raw = packed(raw, alignment);
  int address = raw, slot = 0, selector = 0;
  auto projections = [&](auto &&visit, Record *owner, int base_delta) -> void {
    if (owner->has_anonymous_struct) {
      // Match the byte displacement and, where union lifetimes matter,
      // the path tag. Replay the same projections as direct member access.
      for (auto field : owner->fields)
        if (field->is_base && !field->is_virtual_base)
          visit(visit, field->type->record, base_delta + field->offset);
      for (auto &part : member_projections(*owner)) {
        int at = base_delta + part.offset;
        if (part.path.back()->type->plain != e->type->plain ||
            (!part.selector && at % alignment == 0))
          continue;
        if (!slot) {
          slot = b.alloc(8, 8);
          b.emit(ir::Store, ir::Void, {slot, raw});
        }
        int match = b.emit(ir::Eq, ir::Bool, {delta, b.literal(at, ir::I64)});
        if (part.selector) {
          if (!selector)
            selector = b.emit(ir::Shr, ir::I64,
                              {encoded, b.literal(anonymous_shift, ir::I64)});
          auto tag = b.emit(ir::Eq, ir::Bool,
                            {selector, b.literal(part.selector, ir::I64)});
          match = b.emit(ir::BitAnd, ir::Bool, {match, tag});
        }
        auto selected = b.label(), next = b.label();
        b.branch(match, selected, next);
        b.mark(selected);
        auto p = offset(base, base_delta);
        for (auto step : part.path)
          p = union_field(field_address(p, step), step);
        b.emit(ir::Store, ir::Void, {slot, p});
        b.jump(next);
        b.mark(next);
      }
      return;
    }
    int index = 0;
    for (auto field : owner->fields) {
      auto at = base_delta + field->offset;
      auto offset = owner->is_union ? index : at;
      ++index;
      if (field->is_base && !field->is_virtual_base)
        visit(visit, field->type->record, at);
      // Mixed packing can place a field at an odd offset even in a
      // naturally aligned class. Only relax the selected projection.
      bool unaligned = !owner->is_union && at % alignment &&
                       !field->is_bit_field() &&
                       field->type->plain == e->type->plain;
      if (!field->anonymous_union && !unaligned)
        continue;
      if (!slot) {
        slot = b.alloc(8, 8);
        b.emit(ir::Store, ir::Void, {slot, raw});
      }
      int match = b.emit(ir::Eq, ir::Bool, {delta, b.literal(offset, ir::I64)});
      if (field->anonymous_union) {
        if (!selector)
          selector = b.emit(ir::Shr, ir::I64,
                            {encoded, b.literal(anonymous_shift, ir::I64)});
        int tagged = cast(selector, ir::I64, ir::Bool);
        match = b.emit(ir::BitAnd, ir::Bool, {match, tagged});
      }
      auto selected = b.label(), next = b.label();
      b.branch(match, selected, next);
      b.mark(selected);
      int part = raw;
      if (at % alignment)
        part = packed(part, 1 << std::countr_zero(unsigned(at)));
      if (field->anonymous_union) {
        auto inner = field->type->record;
        describe_union(module, *inner);
        auto ordinal =
            b.emit(ir::Sub, ir::I64, {selector, b.literal(1, ir::I64)});
        part =
            b.emit(ir::UnionField, ir::Ptr, {part, ordinal}, 0, 0, inner->name);
      }
      b.emit(ir::Store, ir::Void, {slot, part});
      b.jump(next);
      b.mark(next);
    }
  };
  projections(projections, record, 0);
  if (slot)
    address = b.emit(ir::Load, ir::Ptr, {slot});
  if (!record->is_union && e->type->size() > 0)
    address = b.emit(ir::Bounds, ir::Ptr, {address}, e->type->size());
  return address;
}

std::pair<int, int> Lower::member_callee(Expr e) {
  int base = place(e->arg());
  base = packed(base, e->arg(1)->type->record->packing);
  int representation = value(e->arg(1));
  auto type = e->arg(1)->type;
  b.loc = e->loc;
  if (checked)
    b.emit(ir::Guard, ir::Void, {member_present(representation, type)}, 6);
  int code = b.emit(ir::Load, ir::Ptr, {representation});
  if (type->size() == 8)
    return {code, base};
  int delta = b.emit(ir::Load, ir::I32, {offset(representation, adjustment)});
  int object = b.emit(ir::Add, ir::Ptr, {base, cast(delta, ir::I32, ir::I64)});
  if (type->ms_member)
    return {code, object};
  int slot = b.emit(ir::Load, ir::I32, {offset(representation, virtual_index)});
  int target = b.alloc(8, 8), self = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {target, code});
  b.emit(ir::Store, ir::Void, {self, object});
  int dynamic = b.label(), ready = b.label();
  b.branch(cast(slot, ir::I32, ir::Bool), dynamic, ready);
  b.mark(dynamic);
  DispatchLayout layout{ctx};
  if (layout.microsoft) {
    int shared = b.label(), lookup = b.label();
    b.branch(cast(code, ir::Ptr, ir::Bool), shared, lookup);
    b.mark(shared);
    auto entry = b.emit(ir::Load, ir::U32, {representation});
    auto within = b.emit(ir::Load, ir::U32, {offset(representation, 4)});
    auto p = vbtable_address(object, cast(entry, ir::U32, ir::I64));
    auto receiver =
        b.emit(ir::Add, ir::Ptr, {p, cast(within, ir::U32, ir::I64)});
    b.emit(ir::Store, ir::Void, {self, receiver});
    b.jump(lookup);
    b.mark(lookup);
    object = b.emit(ir::Load, ir::Ptr, {self});
  }
  auto table = b.emit(ir::Load, ir::Ptr, {object});
  auto index = b.emit(ir::Sub, ir::I32, {slot, b.literal(1)});
  auto bytes = b.emit(
      ir::Mul, ir::I64,
      {cast(index, ir::I32, ir::I64), b.literal(layout.stride(), ir::I64)});
  auto entry =
      b.emit(ir::Add, ir::Ptr, {offset(table, layout.function(0)), bytes});
  auto fn = b.emit(ir::Load, ir::Ptr, {entry});
  b.emit(ir::Store, ir::Void, {target, fn});
  if (layout.caller_adjusts(eval, false)) {
    if (layout.microsoft)
      bytes = b.emit(ir::Neg, ir::I64, {bytes});
    auto address =
        b.emit(ir::Add, ir::Ptr, {offset(table, layout.adjustment(0)), bytes});
    auto adjust = b.emit(ir::Load, ir::I64, {address});
    b.emit(ir::Store, ir::Void, {self, virtual_address(object, table, adjust)});
  }
  b.jump(ready);
  b.mark(ready);
  // Each load allocates an SSA value. Keep the order explicit even when
  // the host constructs the pair's arguments in a different order.
  int callee = b.emit(ir::Load, ir::Ptr, {target});
  int receiver = b.emit(ir::Load, ir::Ptr, {self});
  return {callee, receiver};
}
} // namespace cf::front
