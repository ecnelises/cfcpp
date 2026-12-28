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

  // Constant evaluation uses virtual_address to restore object bounds.
  // A fixed signature cannot forward an ellipsis. Virtual destruction
  // uses cfcpp's separate complete-object protocol.
  bool caller_adjusts(bool eval, bool variadic, bool destructor) const {
    return !microsoft || eval || source_run || variadic || destructor;
  }
};
} // namespace cf::front
