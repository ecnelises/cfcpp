/* cf-test
purpose = "Retain random access but expose an input legacy category for a prvalue transformation."
clauses = ["range.transform.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  auto v = a | std::views::transform([](int x) { return x; });
  using V = decltype(v);
  using I = decltype(v.begin());
  static_assert(std::ranges::random_access_range<V> &&
                !std::ranges::contiguous_range<V>);
  static_assert(
      std::is_same_v<typename I::iterator_category, std::input_iterator_tag>);
  return v.front() + v.back();
}
