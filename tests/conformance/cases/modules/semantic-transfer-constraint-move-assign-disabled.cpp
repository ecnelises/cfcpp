/* cf-test
purpose = "An unsatisfied defaulted move assignment operator still suppresses implicit declaration."
clauses = ["module.import", "class.copy.assign", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_move_assign_disabled.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_assign_disabled;
int main() {
  using Y = X<int>;
  static_assert(!std::is_assignable_v<Y &, Y &&>);
  return 42;
}
