/* cf-test
purpose = "Deduce a concat_view directly even with only one range."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{21, 21};
  std::ranges::concat_view v(a);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::contiguous_range<decltype(v)>);
  return v[0] + *(v.end() - 1);
}
