/* cf-test
purpose = "Treat a range without a matching element as empty."
clauses = ["range.filter.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 3, 5};
  auto v = std::views::filter(a, [](int x) { return x % 2 == 0; });
  return v.begin() == v.end() && v.empty() ? 42 : 1;
}
