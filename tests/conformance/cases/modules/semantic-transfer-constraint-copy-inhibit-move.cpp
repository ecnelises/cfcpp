/* cf-test
purpose = "An unavailable copy constructor still suppresses implicit move declaration."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_inhibit_move.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_inhibit_move;
int main() {
  using Y = X<int>;
  static_assert(!std::is_constructible_v<Y, Y &&>);
  return 42;
}
