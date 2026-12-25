/* cf-test
purpose = "Check all ordered position pairs over repeated iterator types with empty and nonempty intermediate segments."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{1,2,3}, b[]{4}, c[]{5,6};
  auto e = std::views::empty<int>;
  auto v = std::views::concat(a, e, b, c);
  auto first = v.begin();
  for (int i = 0; i <= 6; ++i) {
    auto x = first+i;
    if (i != 6 && *x != i+1) return 1;
    for (int j = 0; j <= 6; ++j) {
      auto y = v.end()-(6-j);
      if (y-x != j-i || (x < y) != (i < j) || (y == x) != (i == j)) return 2;
      auto t = x;
      t += j-i;
      if (t != y) return 3;
      t -= j-i;
      if (t != x) return 4;
    }
  }
  return 42;
}
