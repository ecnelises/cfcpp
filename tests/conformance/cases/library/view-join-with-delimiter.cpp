/* cf-test
purpose = "Insert one converted delimiter between inner ranges and never at either end."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][2]{{1, 2}, {3, 4}, {5, 6}};
  auto v = rows | std::views::join_with(short(9));
  int n = 0;
  for (int x : v) n = 10 * n + x;
  return n == 12934956 ? 42 : 1;
}
