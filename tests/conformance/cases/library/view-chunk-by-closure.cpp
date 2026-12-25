/* cf-test
purpose = "A bound predicate can be composed with a reverse adaptor."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 2, 3, 0, 1};
  auto split = std::views::chunk_by([](int x, int y) { return x < y; });
  auto v = a | (split | std::views::reverse);
  auto i = v.begin();
  auto last = *i++;
  return last.size() == 2 && (*i).size() == 3 && last.front() == 0 ? 42 : 1;
}
