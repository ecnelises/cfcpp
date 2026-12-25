/* cf-test
purpose = "The result is a common bidirectional view with no direct size or borrowed guarantee."
clauses = ["range.join.overview", "range.join.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][2]{{1, 2}, {3, 4}};
  auto v = a | std::views::join;
  using V = decltype(v);
  static_assert(std::ranges::view<V>);
  static_assert(std::ranges::common_range<V> && std::ranges::bidirectional_range<V>);
  static_assert(!std::ranges::random_access_range<V> && !std::ranges::sized_range<V>);
  static_assert(!std::ranges::borrowed_range<V>);
  static_assert(std::same_as<std::ranges::iterator_t<V>, std::ranges::iterator_t<const V>>);
  static_assert(std::same_as<std::ranges::range_reference_t<const V>, int &>);
  return std::ranges::distance(v) == 4 ? 42 : 1;
}
