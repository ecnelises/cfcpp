#pragma once
#include "ir/ir.hpp"

namespace cf::ir {
// CFIR uses the values of the bundled <atomic>. Older instructions and
// internal locking primitives without order operands remain sequential.
enum class MemoryOrder : unsigned {
  Relaxed,
  Consume,
  Acquire,
  Release,
  AcqRel,
  SeqCst
};

constexpr size_t atomic_operands(Op op) {
  switch (op) {
  case AtomicFence:
    return 0;
  case AtomicLoad:
    return 1;
  case AtomicCompare:
    return 3;
  default:
    return 2; // store, exchange
  }
}
} // namespace cf::ir
