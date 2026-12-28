/* cf-test
purpose = "Use the weaker viable copy constructor when computing the exception specification."
clauses = ["module.import", "class.copy.ctor", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
units = ["units/semantic_transfer_constraint_copy_exception.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_transfer_constraint_copy_exception;
int main() {
  using Y = X<int>;
  static_assert(std::is_nothrow_constructible_v<Y, const Y &>);
  return 42;
}
