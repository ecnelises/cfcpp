/* cf-test
purpose = "Distinguish the original get result from materialization of an element of a temporary tuple."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
int main() {
  int a[]{20, 22};
  auto rows = a | std::views::transform([](int i) { return P{0, i}; });
  auto v = rows | std::views::values;
#if __cplusplus >= 202302L
  static_assert(std::same_as<decltype(*v.begin()), int>);
  static_assert(std::same_as<decltype(v[0]), int>);
  int x = *v.begin();
  return x + v[1];
#else
  return std::same_as<decltype(*v.begin()), int&&> ? 20 : 0;
#endif
}
