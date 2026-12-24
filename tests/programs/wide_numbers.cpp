#include <bit>
#include <cstdint>
#include <cstdio>
#include <cwchar>

// The native byte functions come from the host CRT. Cross-check the
// independent wide conversions and recover each finite bit pattern from
// a decimal and a hexadecimal representation.
int main() {
  std::uint64_t state = 0x329a547ecef96c45ULL;
  char narrow[512];
  wchar_t wide[512];
  for (int i = 0; i < 8192; ++i) {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    auto bits = state;
    if (((bits >> 52) & 2047) == 2047)
      bits ^= 1ULL << 52;
    if (i < 4)
      bits = std::uint64_t(i % 2) | std::uint64_t(i / 2) << 63;
    double x = std::bit_cast<double>(bits);
    int width = i % 65 - 32;
    int precision = i % 20;
    auto word = static_cast<unsigned long long>(bits);
    int a = std::snprintf(narrow, sizeof(narrow), "%#*.*llx/%+0*.*e/%#.*g/%.*f",
                          width, precision, word, width, precision, x,
                          precision, x, precision, x);
    int b = std::swprintf(wide, 512, L"%#*.*llx/%+0*.*e/%#.*g/%.*f", width,
                          precision, word, width, precision, x, precision, x,
                          precision, x);
    if (a < 0 || a != b)
      return 1;
    for (int j = 0; j <= a; ++j)
      if (narrow[j] != wide[j]) {
        std::printf("field mismatch at %d, character %d\n", i, j);
        return 2;
      }
    int n = std::swprintf(wide, 512, L"%.17g %a %llu", x, x, word);
    if (n < 0)
      return 3;
    double first, second;
    unsigned long long integer;
    int consumed = 0;
    if (std::swscanf(wide, L"%lf %la %llu%n", &first, &second, &integer,
                     &consumed) != 3 ||
        consumed != n)
      return 4;
    if (std::bit_cast<std::uint64_t>(first) != bits ||
        std::bit_cast<std::uint64_t>(second) != bits || integer != word) {
      std::printf("round trip failed at %d\n", i);
      return 5;
    }
  }
  std::puts("8192 wide number conversions");
}
