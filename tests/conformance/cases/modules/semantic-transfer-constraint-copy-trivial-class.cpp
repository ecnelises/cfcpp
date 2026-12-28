/* cf-test
purpose = "An unsatisfied user-provided copy constructor does not prevent trivial copying."
clauses = ["module.import", "class.copy.ctor", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_trivial_class.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_trivial_class;
int main() {
  using Y = X<int>;
  static_assert(std::is_trivially_copyable_v<Y>);
  return 42;
}
