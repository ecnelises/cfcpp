/* cf-test
purpose = "Deduce the enclosing copy parameter from a mutable member copy"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
  int n;
  X &operator=(X &);
};
struct Y {
  X x;
  Y &operator=(int);
};
static_assert(std::is_assignable_v<Y &, Y &>);
static_assert(!std::is_assignable_v<Y &, const Y &>);
static_assert(!std::is_assignable_v<Y &, Y>);
