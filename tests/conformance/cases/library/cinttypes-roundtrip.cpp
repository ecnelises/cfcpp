/* cf-test
purpose = "Print and scan the extrema of multiple promoted integer widths."
clauses = ["cinttypes.syn", "cstdio.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <inttypes.h>
int main() {
  char out[70];
  std::int8_t a = -42;
  std::uint_least16_t b = 65535;
  std::int64_t c = INT64_MIN;
  std::uintmax_t d = UINTMAX_MAX;
  std::snprintf(out, 70, "%" PRId8 " %" PRIuLEAST16 " %" PRId64 " %" PRIuMAX, a,
                b, c, d);
  if (std::strcmp(out, "-42 65535 -9223372036854775808 18446744073709551615"))
    return 1;
  std::int8_t x;
  std::uint_least16_t y;
  std::int64_t z;
  std::uintmax_t w;
  int n = std::sscanf(out, "%" SCNd8 " %" SCNuLEAST16 " %" SCNd64 " %" SCNuMAX,
                      &x, &y, &z, &w);
  return n == 4 && x == a && y == b && c == z && w == d ? 42 : 2;
}
