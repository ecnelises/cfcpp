/* cf-test
purpose = "Combining mutable and const bases produces a read-only common reference."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20};
  const int b[]{22};
  auto v = std::views::concat(a, b);
  static_assert(std::same_as<decltype(*v.begin()), const int&>);
  static_assert(std::same_as<decltype(std::ranges::iter_move(v.begin())), const int&&>);
  static_assert(!std::indirectly_swappable<decltype(v.begin())>);
  return &v[0] == a && &v[1] == b ? v.front() + v.back() : 0;
}
