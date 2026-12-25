/* cf-test
purpose = "Visit all elements in segment order and write back to different bases."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20, 1}, b[]{9, 21};
  auto v = std::views::concat(a, b);
  static_assert(std::ranges::common_range<decltype(v)>);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  int total = 0;
  for (int& x : v) {
    total += x;
    ++x;
  }
  return total == 51 && b[0] == 10 && a[1] == 2 ? a[0] + b[1] - 1 : 0;
}
