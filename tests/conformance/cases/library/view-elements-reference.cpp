/* cf-test
purpose = "Preserve a reference element even when the tuple itself is a temporary."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{20, 21};
  auto rows = a | std::views::transform([](int& i) { return std::tuple<int&>(i); });
  auto v = rows | std::views::keys;
  static_assert(std::same_as<decltype(*v.begin()), int&>);
  auto i = v.begin();
  int n = *i;
  ++*++i;
  return n + a[1];
}
