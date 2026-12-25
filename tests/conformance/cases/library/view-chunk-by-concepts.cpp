/* cf-test
purpose = "A bidirectional common source forms a bidirectional unsized view of subranges."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 2, 3};
  auto v = std::ranges::chunk_by_view(a, [](int x, int y) { return x < y; });
  using V = decltype(v);
  using I = std::ranges::iterator_t<V>;
  static_assert(std::ranges::common_range<V>);
  static_assert(std::ranges::bidirectional_range<V>);
  static_assert(!std::ranges::random_access_range<V>);
  static_assert(!std::ranges::sized_range<V> && !std::ranges::borrowed_range<V>);
  static_assert(!std::ranges::range<const V>);
  static_assert(std::same_as<std::iter_value_t<I>, std::ranges::subrange<int *>>);
  static_assert(std::same_as<typename std::iterator_traits<I>::iterator_category,
                             std::input_iterator_tag>);
  return v.base().begin() == a && v.pred()(1, 2) ? 42 : 1;
}
