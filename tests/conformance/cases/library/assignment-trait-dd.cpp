/* cf-test
purpose = "A deleted member move and deleted member copy prevent enclosing assignment"
clauses = ["meta.unary.prop","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
  X &operator=(X &&) = delete;
};
struct S {
  X x;
};
static_assert(!std::is_move_assignable_v<S>);
