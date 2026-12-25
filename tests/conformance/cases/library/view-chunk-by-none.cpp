/* cf-test
purpose = "A predicate that always fails produces one chunk per element."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{11, 12, 19};
  auto v = a | std::views::chunk_by([](int, int) { return false; });
  int total = 0;
  for (auto part : v) {
    if (part.size() != 1) return 1;
    total += part.front();
  }
  return total;
}
