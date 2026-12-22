/* cf-test
purpose = "Derived lvalue qualifications propagate to the common base reference"
clauses = ["meta.trans.other","expr.cond"]
mode = "constexpr"
*/
#include <type_traits>
struct B {
  int i;
};
struct D : B {};
static_assert(
    std::is_same_v<std::common_reference_t<const D &, B &>, const B &>);
