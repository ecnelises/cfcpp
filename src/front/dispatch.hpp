#pragma once
#include "front/ast.hpp"

namespace cf::front {
// Encode one class or function identity in a private dispatch or RTTI label.
string dispatch_key(string_view name);

// In cfcpp's general member-function pointer representation a nonzero
// slot denotes a virtual member. The otherwise unused code word can
// then describe a path through a vbtable. The ordinary adjustment goes
// to the vbptr, even after conversion to another member-pointer type.
struct VirtualMember {
  int slot;
  int adjustment;
  uint64_t path = 0;

  explicit VirtualMember(const Function &f)
      : slot(f.vslot.index + 1), adjustment(f.vslot.offset) {
    if (f.owner->has_vbptr())
      if (auto field = f.owner->virtual_at(adjustment)) {
        uint64_t within = adjustment - field->offset;
        path = (within << 32) | uint32_t(4 * field->vbtable_index);
        adjustment = field->link_offset;
      }
  }
};

// Offsets are relative to the pointer stored in the object. On Microsoft
// x64 the first word must be callable and each subsequent slot is a
// single pointer. Leave vfptr[-1] for the complete object locator. Keep
// cfcpp's header and signed adjustments before it, the latter in reverse
// order so a caller need not know the dynamic class's slot count.
struct DispatchLayout {
  bool microsoft;
  bool source_run;
  // Evaluation runs on the VM, but a constant initializer exports its
  // vfptr relocation, including the addend, to the destination object.
  explicit DispatchLayout(const Context &ctx)
      : microsoft(ctx.opt.target.windows_x64() &&
                  ctx.opt.target.abi == Target::MSVC),
        source_run(ctx.opt.source_run) {}

  int address_point(const DispatchTable &table) const {
    return microsoft ? 32 + 8 * int(table.slots.size()) : 0;
  }
  int header() const { return microsoft ? -32 : 0; }
  int stride() const { return microsoft ? 8 : 16; }
  int function(int i) const { return (microsoft ? 0 : 24) + stride() * i; }
  int adjustment(int i) const { return microsoft ? -40 - 8 * i : 32 + 16 * i; }

  bool microsoft_deletion(bool eval) const {
    return microsoft && !eval && !source_run;
  }

  static int destructor_index(const DispatchTable &table) {
    for (size_t i = 0; i < table.slots.size(); ++i)
      if (table.slots[i].target->dtor)
        return int(i);
    return -1;
  }

  // Search the static type, including inherited slots when its destructor
  // is implicit. A secondary base may own the first such slot.
  VirtualLocation deleting_slot(const Record &record, bool eval) const {
    if (microsoft_deletion(eval))
      for (auto &table : record.tables)
        if (int i = destructor_index(table); i >= 0)
          return {i, table.offset};
    return {};
  }

  // Evaluation uses virtual_address to restore object bounds. Native
  // Microsoft entries receive their selected subobject directly, even
  // for an ellipsis. Deleting entries use a separate adjustment path.
  bool caller_adjusts(bool eval, bool destructor) const {
    return !microsoft || eval || source_run || destructor;
  }
};
} // namespace cf::front
