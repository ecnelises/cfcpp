/* cf-test
purpose = "Traverse and size a const view when the callable is const-invocable."
clauses = ["range.transform.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {20, 22};
  const auto v = std::views::transform(a, [](int x) { return x; });
  return v.size() == 2 ? *v.begin() + *--v.end() : 1;
}
