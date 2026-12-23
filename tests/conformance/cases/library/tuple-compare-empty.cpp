/* cf-test
purpose = "Two empty tuples compare equal with strong ordering"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
int main() {
  std::tuple<> a, b;
  static_assert(std::is_same_v<decltype(a <=> b), std::strong_ordering>);
  return a == b && (a <=> b) == 0 ? 42 : 0;
}
