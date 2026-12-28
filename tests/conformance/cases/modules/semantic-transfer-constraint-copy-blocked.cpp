/* cf-test
purpose = "A more constrained deleted copy constructor blocks a weaker viable overload."
clauses = ["module.import", "class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_blocked.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_blocked;
int main() {
  using Y = X<long long>;
  static_assert(!std::is_constructible_v<Y, const Y &>);
  return 42;
}
