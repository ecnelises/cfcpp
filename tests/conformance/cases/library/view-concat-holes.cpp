/* cf-test
purpose = "Skip empty bases during forward and reverse traversal."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20}, b[]{22};
  auto e = std::views::empty<int>;
  const auto v = std::views::concat(e, a, e, e, b, e);
  auto i = v.begin();
  if (*i++ != 20 || *i++ != 22 || i != v.end()) return 1;
  int x = *--i;
  return x + *--i;
}
