/* cf-test
purpose = "An unselected move constructor does not instantiate an invalid exception specification."
clauses = ["module.import", "class.copy.ctor", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_move_overload_exception.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_overload_exception;
using Y = X<int>;
int main() {
  static_assert(std::is_nothrow_constructible_v<Y, Y &&>);
  return 42;
}
