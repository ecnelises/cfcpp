/* cf-test
purpose = "Keep exact-width, pointer and greatest-width integer types consistent with their literal, limit and format macros."
clauses = ["cstdint.syn", "cinttypes.syn", "cstdio.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cinttypes>
#include <cstddef>
#include <cstdio>
#include <type_traits>
using namespace std;
static_assert(is_same_v<decltype(INT64_C(42)), int_least64_t>);
static_assert(is_same_v<decltype(UINT64_C(42)), uint_least64_t>);
static_assert(is_same_v<decltype(INTMAX_C(42)), intmax_t>);
static_assert(is_same_v<decltype(UINTMAX_C(42)), uintmax_t>);
static_assert(is_same_v<decltype(INTPTR_MIN), intptr_t>);
static_assert(is_same_v<decltype(UINTPTR_MAX), uintptr_t>);
static_assert(is_same_v<decltype(PTRDIFF_MAX), ptrdiff_t>);
static_assert(is_same_v<decltype(SIZE_MAX), size_t>);
#ifdef __APPLE__
static_assert(is_same_v<int64_t, long long> && is_same_v<intptr_t, long>);
static_assert(is_same_v<intmax_t, long>);
#endif
int main() {
  char buffer[80];
  int64_t a = 0;
  intptr_t b = 0;
  intmax_t c = 0;
  snprintf(buffer, sizeof buffer, "%" PRId64 " %" PRIdPTR " %" PRIdMAX,
           INT64_MIN, INTPTR_MAX, INTMAX_C(43));
  int n = sscanf(buffer, "%" SCNd64 " %" SCNdPTR " %" SCNdMAX, &a, &b, &c);
  return n == 3 && a == INT64_MIN && b == INTPTR_MAX ? int(c - 1) : 1;
}
