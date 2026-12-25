/* cf-test
purpose = "Compute a forward chunk count and index in constant evaluation using a non-divisible length."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
constexpr int check() {
  int a[]{10, 4, 6, 1, 32};
  std::ranges::chunk_view v(a, 2);
  using V = decltype(v);
  static_assert(std::ranges::borrowed_range<V>);
  static_assert(std::ranges::common_range<const V>);
  static_assert(std::ranges::random_access_range<V>);
  if (v.size() != 3 || v[0].size() != 2 || v[2].size() != 1) return 1;
  auto i = v.begin(), j = v.end();
  if (i + 3 != j || j - i != 3 || i - j != -3) return 2;
  if ((j - 1).base() != a + 4 || (2 + i) <= i) return 3;
  if ((*i)[1] != 4 || i[1][0] != 6) return 4;
  return i[0][0] + j[-1][0];
}
static_assert(check() == 42);
int main() { return check(); }
