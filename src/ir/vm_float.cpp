#include "ir/vm.hpp"
#include <cfenv>

namespace cf::ir {
#ifdef __EMSCRIPTEN__
std::optional<uint64_t> VM::floating_operation(Op, Type, Type, uint64_t,
                                               uint64_t) {
  error("floating-point environment requires a native provider",
        "E.worker.fenv");
}
#else
namespace {
// Guest images use the target register layout. The VM ABI uses MXCSR
// fields even when the compiler itself runs on a different architecture.
struct Environment {
  int shift;
  int rounds[4];
  unsigned invalid, division, overflow, underflow, inexact;
};
constexpr Environment layout(Target::Arch arch) {
  switch (arch) {
  case Target::ARM64:
    return {
        54, {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO}, 1, 2, 4, 8,
        16};
  case Target::RV64:
    return {
        5, {FE_TONEAREST, FE_TOWARDZERO, FE_DOWNWARD, FE_UPWARD}, 16, 8, 4, 2,
        1};
  default:
    return {
        13, {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}, 1, 4, 8, 16,
        32};
  }
}
} // namespace

std::optional<uint64_t> VM::floating_operation(Op op, Type from, Type to,
                                               uint64_t a, uint64_t b) {
  auto image = layout(mod.target.arch);
  auto &bits = current->environment;
  auto mode = image.rounds[(bits >> image.shift) & 3];
  // Never install the guest's raw control word on the host. Isolate each
  // operation so that VM bookkeeping cannot raise guest exceptions.
  std::fenv_t host;
  if (std::feholdexcept(&host))
    error("could not save host floating-point environment");
  if (std::fesetround(mode)) {
    std::fesetenv(&host);
    error("unsupported host floating-point rounding mode");
  }
  auto result = evaluate(op, from, to, a, b, false);
  int flags = std::fetestexcept(FE_ALL_EXCEPT);
  std::fesetenv(&host);
  if (flags & FE_INVALID)
    bits |= image.invalid;
  if (flags & FE_DIVBYZERO)
    bits |= image.division;
  if (flags & FE_OVERFLOW)
    bits |= image.overflow;
  if (flags & FE_UNDERFLOW)
    bits |= image.underflow;
  if (flags & FE_INEXACT)
    bits |= image.inexact;
  return result;
}
#endif
} // namespace cf::ir
