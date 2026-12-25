/* cf-test
purpose = "Traverse a segment boundary during constant evaluation."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "constexpr"
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
constexpr int sum() {
  int a[]{20}, b[]{22};
  auto v = std::views::concat(a, b);
  auto j = v.end();
  int n = *--j;
  return n + *--j;
}
static_assert(sum() == 42);
