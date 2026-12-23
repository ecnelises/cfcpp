#include "front/lower.hpp"
#include "front/union.hpp"

namespace cf::front {
// A member function pointer is a 16-byte value. The first word holds
// the entry address for a nonvirtual call. The next two 32-bit fields
// hold a signed this adjustment and a one-based virtual slot number.
// All-zero bits are null. Keep code pointers as pointers throughout IR
// so constant evaluation and relocatable objects retain their identity.
namespace {
constexpr int adjustment = 8;
constexpr int virtual_index = 12;
} // namespace

int Lower::member_value(Expr e) {
  if (!e->type->member_function())
    return b.literal(e->bits, ir::I64);
  auto storage = allocate(e->type);
  int code = 0, slot = 0;
  if (e->fn && e->fn->is_virtual)
    slot = e->fn->vslot + 1;
  else if (e->fn)
    code = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->fn->symbol);
  b.emit(ir::Store, ir::Void, {storage, code ? code : b.literal(0, ir::Ptr)});
  b.emit(ir::Store, ir::Void, {offset(storage, adjustment), b.literal(0)});
  b.emit(ir::Store, ir::Void,
         {offset(storage, virtual_index), b.literal(slot)});
  temps.push_back({storage, e->type, e});
  return storage;
}

int Lower::member_present(int p) {
  auto code = b.emit(ir::Load, ir::Ptr, {p});
  auto slot = b.emit(ir::Load, ir::I32, {offset(p, virtual_index)});
  return b.emit(ir::BitOr, ir::Bool,
                {cast(code, ir::Ptr, ir::Bool), cast(slot, ir::I32, ir::Bool)});
}

int Lower::member_equal(int lhs, int rhs, bool negate) {
  auto compare = [&](int at, ir::Type kind) {
    auto left = b.emit(ir::Load, kind, {offset(lhs, at)});
    auto right = b.emit(ir::Load, kind, {offset(rhs, at)});
    return b.emit(negate ? ir::Ne : ir::Eq, ir::Bool, {left, right});
  };
  return b.emit(negate ? ir::BitOr : ir::BitAnd, ir::Bool,
                {compare(0, ir::Ptr), compare(adjustment, ir::I64)});
}

int Lower::member_adjust(int p, Ty type, int64_t delta) {
  if (!delta)
    return p;
  // A conversion of null must yield null even for a secondary base.
  if (!type->member_function()) {
    auto present = cast(cast(p, ir::I64, ir::Bool), ir::Bool, ir::I64);
    auto amount =
        b.emit(ir::Mul, ir::I64, {present, b.literal(delta, ir::I64)});
    return b.emit(ir::Add, ir::I64, {p, amount});
  }
  int result = allocate(type);
  b.emit(ir::Copy, ir::Void, {result, p}, type->size());
  auto present = cast(member_present(p), ir::Bool, ir::I32);
  auto amount = b.emit(ir::Mul, ir::I32, {present, b.literal(delta)});
  auto address = offset(result, adjustment);
  auto current = b.emit(ir::Load, ir::I32, {address});
  auto adjusted = b.emit(ir::Add, ir::I32, {current, amount});
  b.emit(ir::Store, ir::Void, {address, adjusted});
  temps.push_back({result, type});
  return result;
}

int Lower::member_place(Expr e) {
  if (e->type->k == K::Fn)
    fail(e->loc, "bound member function must be called", "E.member.call");
  int base = place(e->arg());
  int encoded = value(e->arg(1));
  b.loc = e->loc;
  if (checked)
    b.emit(ir::Guard, ir::Void, {cast(encoded, ir::I64, ir::Bool)}, 6);
  auto delta =
      b.emit(ir::Sub, ir::I64, {encoded, b.literal(member_bias, ir::I64)});
  auto record = e->arg(1)->type->record;
  if (record->is_union) {
    if (!checked)
      return base;
    describe_union(module, *record);
    return b.emit(ir::UnionField, ir::Ptr, {base, delta}, 0, 0, record->name);
  }
  auto address = b.emit(ir::Add, ir::Ptr, {base, delta});
  if (checked && e->type->size() > 0)
    address = b.emit(ir::Bounds, ir::Ptr, {address}, e->type->size());
  return address;
}

std::pair<int, int> Lower::member_callee(Expr e) {
  int base = place(e->arg());
  int representation = value(e->arg(1));
  b.loc = e->loc;
  if (checked)
    b.emit(ir::Guard, ir::Void, {member_present(representation)}, 6);
  int code = b.emit(ir::Load, ir::Ptr, {representation});
  int delta = b.emit(ir::Load, ir::I32, {offset(representation, adjustment)});
  int object = b.emit(ir::Add, ir::Ptr, {base, cast(delta, ir::I32, ir::I64)});
  int slot = b.emit(ir::Load, ir::I32, {offset(representation, virtual_index)});
  int target = b.alloc(8, 8), self = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {target, code});
  b.emit(ir::Store, ir::Void, {self, object});
  int dynamic = b.label(), ready = b.label();
  b.branch(cast(slot, ir::I32, ir::Bool), dynamic, ready);
  b.mark(dynamic);
  auto table = b.emit(ir::Load, ir::Ptr, {object});
  auto index = b.emit(ir::Sub, ir::I32, {slot, b.literal(1)});
  auto bytes = b.emit(ir::Mul, ir::I64,
                      {cast(index, ir::I32, ir::I64), b.literal(16, ir::I64)});
  auto entry = b.emit(ir::Add, ir::Ptr, {offset(table, 24), bytes});
  auto fn = b.emit(ir::Load, ir::Ptr, {entry});
  auto adjust = b.emit(ir::Load, ir::I64, {offset(entry, 8)});
  b.emit(ir::Store, ir::Void, {target, fn});
  b.emit(ir::Store, ir::Void,
         {self, b.emit(ir::Add, ir::Ptr, {object, adjust})});
  b.jump(ready);
  b.mark(ready);
  return {b.emit(ir::Load, ir::Ptr, {target}),
          b.emit(ir::Load, ir::Ptr, {self})};
}
} // namespace cf::front
