/* cf-test
purpose = "Consecutive windows share their overlapping element by reference."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
#include <span>
constexpr int check() {
  int a[]{1, 2, 3};
  std::ranges::slide_view v(a, 2);
  static_assert(std::same_as<decltype(v[0]), std::span<int>>);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(std::ranges::borrowed_range<decltype(v)>);
  auto first = v[0], next = v[1];
  first[1] = 42;
  return a[1] == 42 && first.data() + 1 == next.data() ? next[0] : 1;
}
static_assert(check() == 42);
int main() { return check(); }
