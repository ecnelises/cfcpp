#include "front/layout.hpp"
#include "front/lower.hpp"
#include <algorithm>

namespace cf::front {
namespace {
void memory_location(ir::Inst &access, Variable *field) {
  auto [first, last] = bit_group(field);
  access.bit_group_back = field->offset - first->offset;
  access.bit_group_bytes = last->offset - first->offset +
                           (int64_t(last->bit_width) + last->bit_shift + 7) / 8;
}
ir::Type unit_type(Ty type) {
  switch (type->size()) {
  case 1:
    return ir::U8;
  case 2:
    return ir::U16;
  case 4:
    return ir::U32;
  default:
    return ir::U64;
  }
}
} // namespace

unsigned Lower::bit_tag(Variable *field) {
  if (!field)
    return 0;
  // Equal widths and shifts may designate different memory locations
  // in the two arms of a glvalue conditional. Give each declaration a
  // stable local number, including through nested conditionals.
  // The register limit bounds the number of fields in a function.
  auto tag = unsigned(bit_tags.size()) + 1;
  return bit_tags.try_emplace(field, tag).first->second;
}

void Lower::remember_bits(BitChoice &choice, int address, Variable *field) {
  auto add = [&](Variable *item) {
    if (std::ranges::find(choice.choices, item) == choice.choices.end())
      choice.choices.push_back(item);
  };
  int key;
  if (auto found = selected_bits.find(address); found != selected_bits.end()) {
    key = b.emit(ir::Load, ir::U32, {found->second.slot});
    for (auto item : found->second.choices)
      add(item);
  } else {
    key = b.literal(bit_tag(field), ir::U32);
    add(field);
  }
  b.emit(ir::Store, ir::Void, {choice.slot, key});
}
int Lower::access_bits(int p, Ty t, const BitChoice &choice,
                       std::optional<int> write) {
  auto kind = t->ir_type();
  auto result = write ? 0 : b.alloc(t->size(), t->align());
  int key = b.emit(ir::Load, ir::U32, {choice.slot});
  int end = b.label();
  for (size_t i = 0; i < choice.choices.size(); ++i) {
    auto field = choice.choices[i];
    int next = 0;
    if (i + 1 < choice.choices.size()) {
      int test =
          b.emit(ir::Eq, ir::Bool, {key, b.literal(bit_tag(field), ir::U32)});
      int selected = b.label();
      next = b.label();
      b.branch(test, selected, next);
      b.mark(selected);
    }
    if (write) {
      if (field)
        store_bits(p, *write, t, field);
      else
        store(p, *write, t);
    } else {
      int part = field ? load_bits(p, t, field) : load(p, t);
      b.emit(ir::Store, ir::Void, {result, part});
    }
    b.jump(end);
    if (next)
      b.mark(next);
  }
  b.mark(end);
  if (write)
    return 0;
  int id = b.emit(ir::Load, kind, {result});
  out.code.back().byte_transfer = checked && transfer_byte(t);
  return id;
}

int Lower::load_bits(int p, Ty type, Variable *field) {
  using namespace ir;
  auto width = field->value_bits(), shift = field->bit_shift;
  auto result = type->ir_type();
  auto representation = result;
  if (type->k == K::Enum && !type->fixed_base && sign(result)) {
    // A positive enumerator can fill the top bit of a narrow field
    // when the values of the unfixed enum are all non-negative.
    auto &members = ctx.enumerators.at(type->plain);
    if (std::ranges::none_of(
            members, [](auto v) { return int64_t(v->folded->bits) < 0; }))
      representation = unit_type(type);
  }
  if (checked) {
    auto id = b.emit(LoadBits, representation, {p}, width, shift);
    memory_location(out.code.back(), field);
    out.code.back().vol = type->is_volatile;
    out.code.back().byte_transfer = transfer_byte(type);
    return cast(id, representation, result);
  }
  auto unit = unit_type(type);
  int raw = b.emit(Load, unit, {p});
  out.code.back().vol = type->is_volatile;
  auto bits = cast(raw, unit, U64);
  if (shift)
    bits = b.emit(Shr, U64, {bits, b.literal(shift, U64)});
  if (sign(representation) && width < 64) {
    int distance = b.literal(64 - width, U64);
    bits = b.emit(Shl, U64, {bits, distance});
    int signed_bits = cast(bits, U64, I64);
    auto extracted = b.emit(Shr, I64, {signed_bits, cast(distance, U64, I64)});
    return cast(extracted, I64, result);
  }
  if (width < 64)
    bits =
        b.emit(BitAnd, U64, {bits, b.literal(UINT64_MAX >> (64 - width), U64)});
  return cast(bits, U64, result);
}

void Lower::store_bits(int p, int value, Ty type, Variable *field) {
  using namespace ir;
  auto width = field->value_bits(), shift = field->bit_shift;
  if (checked) {
    b.emit(StoreBits, Void, {p, value}, width, shift);
    memory_location(out.code.back(), field);
    out.code.back().vol = type->is_volatile;
    return;
  }
  auto unit = unit_type(type);
  const auto mask = UINT64_MAX >> (64 - width);
  auto bits = cast(value, type->ir_type(), U64);
  if (width < 8 * size(unit)) {
    int old = b.emit(Load, unit, {p});
    out.code.back().vol = type->is_volatile;
    int rest = b.emit(BitAnd, U64,
                      {cast(old, unit, U64), b.literal(~(mask << shift), U64)});
    bits = b.emit(BitAnd, U64, {bits, b.literal(mask, U64)});
    if (shift)
      bits = b.emit(Shl, U64, {bits, b.literal(shift, U64)});
    bits = b.emit(BitOr, U64, {rest, bits});
  }
  b.emit(Store, Void, {p, cast(bits, U64, unit)});
  out.code.back().vol = type->is_volatile;
}
} // namespace cf::front
