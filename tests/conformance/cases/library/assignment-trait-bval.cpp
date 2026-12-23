/* cf-test
purpose = "A by-value assignment operator is neither trivial nor implicitly nonthrowing"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct S {
  int n;
  S &operator=(S v) {
    n = v.n + 1;
    return *this;
  }
};
static_assert(std::is_assignable_v<S &, const S &>);
static_assert(!std::is_nothrow_assignable_v<S &, const S &>);
static_assert(!std::is_trivially_assignable_v<S &, const S &>);
