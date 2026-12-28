/* cf-test
purpose = "An unavailable move constructor still causes implicit copy assignment to be deleted."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_move_inhibit_assignment.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_inhibit_assignment;
int main() {
  using Y = X<int>;
  static_assert(!std::is_assignable_v<Y &, const Y &>);
  return 42;
}
