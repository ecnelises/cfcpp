/* cf-test
purpose = "An unsatisfied defaulted move constructor still suppresses implicit declaration."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_move_disabled.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_disabled;
int main() {
  using Y = X<int>;
  static_assert(!std::is_constructible_v<Y, Y &&>);
  return 42;
}
