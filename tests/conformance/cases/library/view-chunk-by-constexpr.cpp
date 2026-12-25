/* cf-test
purpose = "Chunk iteration, decrement and dereference can be evaluated during constant evaluation."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
static_assert([] {
  int a[]{1, 3, 0, 4};
  auto v = a | std::views::chunk_by([](int x, int y) { return x < y; });
  auto i = v.end();
  auto last = *--i;
  return last.size() == 2 && last.front() == 0 && (*v.begin()).back() == 3;
}());
