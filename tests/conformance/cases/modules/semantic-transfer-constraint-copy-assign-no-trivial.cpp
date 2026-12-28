/* cf-test
purpose = "An unavailable defaulted copy assignment operator cannot make an operation trivially viable."
clauses = ["module.import", "class.copy.assign", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_assign_no_trivial.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_assign_no_trivial;
int main() {
  using Y = X<int>;
  static_assert(!std::is_trivially_assignable_v<Y &, const Y &>);
  return 42;
}
