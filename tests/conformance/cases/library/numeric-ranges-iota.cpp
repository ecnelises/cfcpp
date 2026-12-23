/* cf-test
purpose = "Return the output iterator and incremented value in the range overload."
clauses = ["numeric.iota"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_iota = 202202}
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
constexpr int f() {
  int a[4];
  auto r = std::ranges::iota(a, 38);
  static_assert(
      std::is_same_v<decltype(r), std::ranges::iota_result<int *, int>>);
  return r.out == a + 4 && a[0] == 38 && a[3] == 41 ? r.value : 1;
}
static_assert(f() == 42);
int main() { return f(); }
