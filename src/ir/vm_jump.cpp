#include "ir/vm.hpp"
#include <algorithm>

namespace cf::ir {
namespace {
constexpr size_t buffer_size = 256;
}

void VM::leave_frame(bool jumping) {
  auto &frame = current->calls.back();
  if (frame.started_list) {
    auto local = [&](auto &entry) { return entry.second == frame.serial; };
    if (checked && !jumping && std::ranges::any_of(active_lists, local))
      ub("va-list",
         "missing va_end before returning from variadic argument handling");
    if (!checked || jumping)
      std::erase_if(active_lists, local);
  }
  if (frame.saved_context)
    std::erase_if(continuations, [&](auto &entry) {
      return entry.second.serial == frame.serial;
    });
  if (auto block = frame.argument_block.bits) {
    sequences.erase(block);
    release(block);
  }
  if (frame.frame_address)
    release(frame.frame_address);
  for (auto p : frame.slots)
    if (p && memory.contains(p))
      release(p);
  if (frame.observed_call && !jumping)
    evaluation_calls->entries[frame.observed_call - 1].returned = steps;
  current->trace.pop_back();
  registers -= frame.values.size();
  current->calls.pop_back();
}

void VM::save_context(Value buffer, int result) {
  if (strict)
    error("setjmp in a constant expression");
  resolve(buffer, buffer_size, true, 16);
  auto &frame = current->calls.back();
  // Guest bytes carry an opaque identifier. Only the interpreter has
  // access to the saved control state and the owning frame's identity.
  auto token = pack(generation + 1, 8);
  token.resize(buffer_size);
  put(buffer, token, {});
  frame.saved_context = true;
  continuations[buffer.bits] = {frame.serial,          ++generation, next,
                                current->calls.size(), frame.pc,     result};
}

void VM::restore_context(Value buffer, int value) {
  if (strict)
    error("longjmp in a constant expression");
  resolve(buffer, buffer_size, false, 16);
  auto it = continuations.find(buffer.bits);
  if (it == continuations.end())
    ub("longjmp", "no live setjmp for this buffer");
  auto point = it->second;
  auto &calls = current->calls;
  if (calls.size() < point.depth ||
      calls[point.depth - 1].serial != point.serial)
    ub("longjmp", "saved context belongs to a different thread");
  auto token = pack(point.generation, 8);
  token.resize(buffer_size);
  if (read_bytes(buffer, buffer_size) != token)
    ub("longjmp", "saved jump buffer was modified");
  while (calls.size() > point.depth)
    leave_frame(true);
  auto &frame = calls.back();
  // Allocations have monotonically increasing guest addresses. Drop
  // automatic objects constructed after setjmp while retaining earlier
  // storage and the current values of volatile objects.
  for (auto p : frame.slots) {
    if (!p || !memory.contains(p))
      continue;
    if (p >= point.watermark) {
      release(p);
      continue;
    }
    auto &region = memory.at(p);
    if (checked && region.last_write >= point.generation) {
      region.forget(0, region.bytes.size());
      std::ranges::replace(region.initialized, char(Initialized), char(0));
    }
  }
  frame.pc = point.pc;
  auto &result = frame.values[point.result];
  result = value ? value : 1;
  result.type = I32;
}
} // namespace cf::ir
