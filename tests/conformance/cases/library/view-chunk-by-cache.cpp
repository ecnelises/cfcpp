/* cf-test
purpose = "Repeated begin calls reuse the first boundary and a copy finds the same chunk."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int calls = 0;
  int a[]{1, 2, 3, 0};
  auto v = a | std::views::chunk_by([&](int x, int y) { ++calls; return x < y; });
  auto first = v.begin();
  int work = calls;
  auto again = v.begin();
  if (work == 0 || calls != work || first != again) return 1;
  auto copy = v;
  auto chunk = *copy.begin();
  return chunk.begin() == a && chunk.size() == 3 ? 42 : 2;
}
