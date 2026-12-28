/* cf-test
purpose = "An unsatisfied defaulted copy constructor still suppresses implicit declaration."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_disabled.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_disabled;
int main() {
  using Y = X<int>;
  static_assert(!std::is_constructible_v<Y, const Y &>);
  return 42;
}
