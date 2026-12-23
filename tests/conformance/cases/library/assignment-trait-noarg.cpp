/* cf-test
purpose = "Keep implicit copy and move assignments nonthrowing beside a converting overload"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct S {
  int n;
  S &operator=(int v) {
    n = v;
    return *this;
  }
};
static_assert(std::is_nothrow_copy_assignable_v<S>);
static_assert(std::is_nothrow_move_assignable_v<S>);
static_assert(!std::is_nothrow_assignable_v<S &, int>);
