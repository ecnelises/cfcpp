/* cf-test
purpose = "A less constrained user-provided copy constructor does not prevent trivial copying when superseded."
clauses = ["module.import", "class.copy.ctor", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_trivial_strong.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_trivial_strong;
int main() {
  using Y = X<long long>;
  static_assert(std::is_trivially_copyable_v<Y>);
  return 42;
}
