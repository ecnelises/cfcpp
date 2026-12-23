/* cf-test
purpose = "A floating-point second element yields a partial ordering"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::pair<int, double> a(1, 2.0), b(1, 3.0);
  static_assert(std::same_as<decltype(a <=> b), std::partial_ordering>);
  return a < b ? 42 : 0;
}
