/* cf-test
purpose = "Cover the empty range, a chunk wider than the input and the smallest chunk size."
clauses = ["range.chunk.overview", "range.chunk.view.fwd", "range.chunk.fwd.iter"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int main() {
  int a[]{20, 22};
  auto zero = std::views::empty<int> | std::views::chunk(1);
  auto all = a | std::views::chunk(5);
  auto unit = std::views::chunk(a, 1);
  if (!zero.empty() || all.size() != 1 || unit.size() != 2) return 1;
  return (*all.begin())[0] + unit[1][0];
}
