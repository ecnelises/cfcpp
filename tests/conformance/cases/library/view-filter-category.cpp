/* cf-test
purpose = "Reduce a random-access base to bidirectional iteration and suppress const forward iteration."
clauses = ["range.filter.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 42};
  auto v = a | std::views::filter([](int x) { return x > 0; });
  using R = decltype(v);
  using I = decltype(v.begin());
  static_assert(std::ranges::bidirectional_range<R> &&
                !std::ranges::random_access_range<R>);
  static_assert(!std::ranges::range<const R>);
  static_assert(std::is_same_v<typename I::iterator_category,
                               std::bidirectional_iterator_tag>);
  return v.back();
}
