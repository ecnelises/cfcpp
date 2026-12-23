/* cf-test
purpose = "Propagate the implicit exception specification through class prvalue assignment"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct S {
  int n;
  S &operator=(int) noexcept;
};
static_assert(noexcept(S{} = S{}));
