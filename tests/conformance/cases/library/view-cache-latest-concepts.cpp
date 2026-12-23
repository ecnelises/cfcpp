/* cf-test
purpose = "Expose only move-only single-pass iteration with a distinct sentinel."
clauses = ["range.cache.latest.view"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::cache_latest;
  using V = decltype(v);
  using I = decltype(v.begin());
  static_assert(std::ranges::input_range<V> && !std::ranges::forward_range<V> &&
                !std::ranges::common_range<V>);
  static_assert(!std::ranges::borrowed_range<V> &&
                !std::ranges::range<const V>);
  static_assert(!std::is_copy_constructible_v<I> &&
                !std::is_default_constructible_v<I>);
  static_assert(std::is_same_v<decltype(v.begin()++), void>);
  int s = 0;
  for (int i : v)
    s += i;
  return s;
}
