/* cf-test
purpose = "Select views::all directly for a single input range."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20, 22};
  auto v = std::views::concat(a);
  static_assert(std::same_as<decltype(v), decltype(std::views::all(a))>);
  static_assert(std::ranges::contiguous_range<decltype(v)>);
  static_assert(std::ranges::borrowed_range<decltype(v)>);
  return v.front() + v.back();
}
