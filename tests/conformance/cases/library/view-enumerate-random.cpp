/* cf-test
purpose = "Maintain the position through all random access updates and comparisons."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{20, 7, 22};
  std::ranges::enumerate_view v(a);
  auto f = v.begin();
  auto i = v.end();
  if (i.index() != 3 || i - f != 3 || f - i != -3 || !(i > f && f <= i)) return 1;
  if ((f + 1).base() != a + 1 || i < f || !(i >= f)) return 2;
  auto j = i--;
  if (j != v.end() || i.index() != 2 || (2 + f) != v.end() - 1) return 3;
  i -= 2;
  i += 1;
  if (--i != f || i++ != f || i.index() != 1 || i[-1] != *f) return 4;
  return std::get<1>(*f) + std::get<1>(i[1]);
}
