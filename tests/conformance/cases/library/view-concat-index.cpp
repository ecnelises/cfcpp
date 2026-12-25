/* cf-test
purpose = "Cross segment boundaries in both directions and use signed offsets."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int main() {
  int a[]{20, 1}, b[]{2, 22};
  auto v = std::views::concat(a, b);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  auto i = v.begin();
  auto end = v.end();
  if (end-i != 4 || i-end != -4 || v.size() != 4) return 1;
  ++i;
  if (*i != 1 || *--end != 22 || i[1] != 2 || end[-1] != 2) return 2;
  if (i >= end || end <= i || !(i < end && end > i && (i <=> end) < 0)) return 3;
  if (2+i != end || end-2 != i) return 4;
  return v[0] + *(i+2);
}
