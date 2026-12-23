/* cf-test
purpose = "Transform a random-access lvalue range without materializing the output."
clauses = ["range.transform.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 21};
  auto r = std::views::transform(a, [](int x) { return 2 * x; });
  return r[1];
}
