/* cf-test
purpose = "Forward-only sources do not provide decrement on chunk iterators."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
#include <forward_list>
int main() {
  std::forward_list<int> a{5, 10, 3, 7, 17};
  auto v = a | std::views::chunk_by([](int x, int y) { return x < y; });
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  int total = 0;
  int count = 0;
  for (auto chunk : v) {
    ++count;
    for (int n : chunk) total += n;
  }
  return count == 2 ? total : 1;
}
