/* cf-test
purpose = "A floating alternative weakens the common comparison category to partial ordering"
clauses = ["variant.relops","cmp.common"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
using V = std::variant<int, double>;
static_assert(std::is_same_v<decltype(std::declval<V>() <=> std::declval<V>()),
                             std::partial_ordering>);
int main() {
  V a = 21.5, b = 20.5;
  return (a <=> b) > 0 ? 42 : 1;
}
