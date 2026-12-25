/* cf-test
purpose = "Use keys_view and values_view with the all view as template argument."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  P a[]{{20, 22}};
  using V = std::views::all_t<decltype((a))>;
  std::ranges::keys_view<V> k(std::views::all(a));
  std::ranges::values_view<V> v(std::views::all(a));
  return k.base().begin()->first + *v.begin();
}
