/* cf-test
purpose = "Use a const lvalue for assignment and move the incremented state to the result."
clauses = ["numeric.iota"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_iota = 202202}
*/
#include <numeric>
#include <algorithm>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
struct Step {
  using difference_type = int;
  int value;
  constexpr Step(int x) : value(x) {}
  Step(const Step &) = delete;
  constexpr Step(Step &&) = default;
  constexpr Step &operator=(Step &&) = default;
  constexpr Step &operator++() {
    ++value;
    return *this;
  }
  constexpr void operator++(int) { ++value; }
  constexpr operator int() const & { return value; }
  operator int() & = delete;
};
int main() {
  int a[3];
  auto r = std::ranges::iota(a, Step(39));
  return r.out == a + 3 && a[0] == 39 && a[2] == 41 ? r.value.value : 1;
}
