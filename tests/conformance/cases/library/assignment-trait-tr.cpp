/* cf-test
purpose = "Respect a better forwarding template for a mutable source"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct S {
  int n;
  template <class T> S &operator=(T &&v) {
    n = 1;
    return *this;
  }
};
static_assert(std::is_trivially_assignable_v<S &, const S &>);
static_assert(std::is_trivially_assignable_v<S &, S>);
static_assert(!std::is_trivially_assignable_v<S &, S &>);
static_assert(!std::is_nothrow_assignable_v<S &, S &>);
