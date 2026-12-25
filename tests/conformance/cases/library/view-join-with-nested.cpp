/* cf-test
purpose = "The result composes with chunk_by over prvalue subranges."
clauses = ["range.join.with.overview", "range.join.with.view", "range.chunk.by.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202, __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 2, 0, 3, 1};
  auto v = a | std::views::chunk_by([](int x, int y) { return x < y; })
             | std::views::join_with(9);
  int n = 0;
  for (int x : v) n = 10 * n + x;
  return n == 1290391 ? 42 : 1;
}
