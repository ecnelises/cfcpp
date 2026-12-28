#pragma once
#include "front/ast.hpp"

namespace cf::front {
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
    if (microsoft_deletion(eval) && record.virtual_bases.empty())
      for (auto &table : record.tables)
        if (int i = destructor_index(table); i >= 0)
          return {i, table.offset};
    return {};
  }

  // Constant evaluation uses virtual_address to restore object bounds.
  // A fixed signature cannot forward an ellipsis. The scalar deleting
  // entry performs its own adjustment outside the ordinary call path.
  bool caller_adjusts(bool eval, bool variadic, bool destructor) const {
    return !microsoft || eval || source_run || variadic || destructor;
  }
};
} // namespace cf::front
