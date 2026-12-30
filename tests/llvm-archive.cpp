// Pull the platform-specific stack and atomic objects, the C regular
// expression engine and out-of-line floating-point data from the archives.
#include "llvm/ADT/APFloat.h"
#include "llvm/Support/Atomic.h"
#include "llvm/Support/ProgramStack.h"
#include "llvm/Support/Regex.h"
#include <cstdio>
#include <string>

namespace {
__declspec(noinline) bool frames(unsigned remaining, uintptr_t parent) {
  auto here = llvm::getStackPointer();
  if (!here || here == parent)
    return false;
  if (remaining && !frames(remaining - 1, here))
    return false;
  return llvm::getStackPointer() != 0;
}
} // namespace

int main() {
  if (!frames(32, 0) || !llvm::getDefaultStackSize())
    return 1;
  llvm::Regex valid("^(ab|cd)[0-9]+$");
  llvm::Regex invalid("(");
  std::string message;
  if (!valid.isValid() || invalid.isValid(message) || message.empty())
    return 2;
  volatile llvm::sys::cas_flag flag = 0;
  for (unsigned i = 0; i != 256; ++i) {
    auto before = llvm::sys::CompareAndSwap(&flag, i + 1, i);
    llvm::sys::MemoryFence();
    auto rejected = llvm::sys::CompareAndSwap(&flag, 0, i);
    if (before != i || rejected != i + 1 || flag != i + 1)
      return 3;
    std::string name = (i & 1 ? "ab" : "cd") + std::to_string(i);
    if (!valid.match(name) || valid.match(name + "!"))
      return 4;
    double value = (static_cast<int>(i) - 128) * 0.125;
    llvm::APFloat number(value);
    if (&number.getSemantics() != &llvm::APFloat::IEEEdouble() ||
        number.convertToDouble() != value)
      return 5;
    auto bits = number.bitcastToAPInt().getZExtValue();
    std::printf("%s %u %u %llu\n", name.c_str(), unsigned(before),
                unsigned(rejected), static_cast<unsigned long long>(bits));
  }
}
