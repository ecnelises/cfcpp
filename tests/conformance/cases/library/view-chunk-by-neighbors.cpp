/* cf-test
purpose = "Each comparison uses the previous element even when the predicate is not transitive."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 2, 3, 9, 10};
  auto v = std::views::chunk_by(a, [](int x, int y) { return y - x == 1; });
  auto i = v.begin();
  auto first = *i++;
  auto last = *i++;
  return first.size() == 3 && last.size() == 2 && i == v.end() ? 42 : 1;
}
