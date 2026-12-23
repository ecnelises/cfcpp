/* cf-test
purpose = "Compose two unary projection closures before a range is supplied."
clauses = ["range.adaptor.object","range.transform.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  auto op = std::views::transform([](int x) { return x + 1; }) |
            std::views::transform([](int x) { return x * 2; });
  int a[] = {20};
  auto v = a | op;
  return v[0];
}
