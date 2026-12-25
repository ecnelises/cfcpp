/* cf-test
purpose = "An empty range produces no chunks and never calls the predicate."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{42};
  auto empty = std::ranges::subrange(a, a);
  int calls = 0;
  auto v = empty | std::views::chunk_by([&](int, int) { ++calls; return true; });
  return v.begin() == v.end() && v.empty() && calls == 0 ? 42 : 1;
}
