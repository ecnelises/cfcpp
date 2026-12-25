/* cf-test
purpose = "Swap inner and pattern elements through the iterator customization point."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {2}, {3}};
  int p[]{7};
  auto v = std::views::join_with(rows, p);
  auto i = v.begin(), j = i;
  ++j;
  std::ranges::iter_swap(i, j);
  auto k = j;
  ++k;
  ++k;
  int n = std::ranges::iter_move(k);
  return n == 1 && p[0] == 1 && rows[0][0] == 7 ? 42 : 1;
}
