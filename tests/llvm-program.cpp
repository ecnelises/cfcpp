// Differential client for the unmodified LLVM Support sources.
#include "llvm/ADT/APInt.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Support/JSON.h"
#include <cstdio>

namespace {
int integers() {
  for (unsigned width = 1; width <= 512; ++width) {
    auto x = llvm::APInt::getOneBitSet(width, width - 1);
    x |= llvm::APInt::getLowBitsSet(width, (width + 1) / 3);
    auto y = llvm::APInt::getHighBitsSet(width, width / 2);
    for (auto shift :
         {0u, 1u, 17u, 63u, 64u, 65u, width - 1, width, width + 1}) {
      auto rot = x.rotl(shift);
      if (rot.rotr(shift) != x)
        return 1;
      auto product = (rot + y) * (x - y);
      auto mixed = product.ashr(shift % width) ^ y.shl(shift % width);
      std::printf("%u %u %u %u %u", width, shift, rot.popcount(),
                  product.countl_zero(), product.countr_zero());
      for (unsigned i = 0; i < mixed.getNumWords(); ++i)
        std::printf(" %016llx", (unsigned long long)mixed.getRawData()[i]);
      std::putchar('\n');
    }
  }
  return 0;
}

int strings() {
  char text[260];
  for (unsigned i = 0; i < 260; ++i)
    text[i] = char(i & 255);
  llvm::StringRef bytes(text, 260);
  for (unsigned i = 0; i <= 256; ++i) {
    auto a = bytes.substr(i);
    auto b = bytes.slice(i / 2, i);
    std::printf("%u %u %u %u %u %d\n", i, unsigned(a.find("XY")),
                unsigned(a.find_first_of("aBx")), unsigned(a.rfind('Z')),
                unsigned(a.trim().size()), a.compare_insensitive(b));
  }
  return 0;
}

int validate_utf8() {
  unsigned count = 0;
  for (unsigned lead = 0; lead < 256; ++lead)
    for (unsigned next = 0; next < 256; ++next) {
      const char raw[6] = {'c',        'f',        char(lead),
                           char(next), char(0x80), char(0x80)};
      size_t offset = 11;
      bool valid = llvm::json::isUTF8(llvm::StringRef(raw, 4), &offset);
      count += valid;
      std::printf("%d/%u\n", int(valid), unsigned(offset));
    }
  std::printf("valid=%u\n", count);
  return 0;
}

int repair_utf8() {
  for (unsigned b = 0; b < 256; ++b) {
    char c[] = {char(b), 'X', char(0xc3), char(0xa9)};
    auto s = llvm::json::fixUTF8(llvm::StringRef(c, 4));
    if (!llvm::json::isUTF8(s))
      return 1;
    for (char x : s)
      std::printf("%02x", unsigned((unsigned char)x));
    std::printf("\n");
  }
  return 0;
}
} // namespace
int main() {
  return integers() || strings() || validate_utf8() || repair_utf8();
}
