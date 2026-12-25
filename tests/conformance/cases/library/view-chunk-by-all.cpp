/* cf-test
purpose = "A predicate that always succeeds produces a single chunk spanning the source."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{4, 5, 6};
  auto v = a | std::views::chunk_by([](int, int) { return true; });
  auto i = v.begin();
  auto c = *i++;
  return c.begin() == a && c.end() == a + 3 && i == v.end() ? 42 : 1;
}
