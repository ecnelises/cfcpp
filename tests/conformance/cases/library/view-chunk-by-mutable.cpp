/* cf-test
purpose = "A chunk is a writable subrange of the original storage."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{20, 21, 1};
  auto v = std::views::chunk_by(a, [](int x, int y) { return x < y; });
  auto first = *v.begin();
  first[1] = 22;
  return a[0] + a[1];
}
