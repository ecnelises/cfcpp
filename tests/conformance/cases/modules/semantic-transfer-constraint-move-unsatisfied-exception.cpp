/* cf-test
purpose = "An unsatisfied move constructor does not instantiate an invalid exception specification."
clauses = ["module.import", "class.copy.ctor", "special", "except.spec", "temp.constr.order"]
units = ["units/semantic_transfer_constraint_move_unsatisfied_exception.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_move_unsatisfied_exception;
int main() {
  using Y = X<int>;
  Y a;
  a.n = 42;
  Y b(static_cast<Y &&>(a));
  return b.n;
}
