/* cf-test
purpose = "A distinct sentinel stops the chunk iterator when its interval becomes empty."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
#include <iterator>
int main() {
  int a[]{1, 2, 0, 1};
  auto r = std::ranges::subrange(std::counted_iterator(a, 4), std::default_sentinel);
  auto v = r | std::views::chunk_by([](int x, int y) { return x < y; });
  static_assert(!std::ranges::common_range<decltype(v)>);
  static_assert(std::same_as<decltype(v.end()), std::default_sentinel_t>);
  auto i = v.begin();
  auto first = *i++;
  auto second = *i++;
  return first.size() == 2 && second.size() == 2 && std::default_sentinel == i ? 42 : 1;
}
