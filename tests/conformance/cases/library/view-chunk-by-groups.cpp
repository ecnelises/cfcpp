/* cf-test
purpose = "The boundary element is the first element of the following chunk."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{7, 7, 7, 10, 10, 5, 6};
  auto v = a | std::views::chunk_by([](int x, int y) { return x == y; });
  int n = 0;
  for (auto g : v) n += int(g.size() * g.front());
  return n == 52 ? 42 : 1;
}
