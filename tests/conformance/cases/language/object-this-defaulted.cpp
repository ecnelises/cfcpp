/* cf-test
purpose = "Preserve trivial and non-throwing assignment traits on a defaulted declaration"
clauses = ["dcl.fct","class.copy.assign","meta.unary.prop"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <type_traits>
struct S {
  int x;
  S &operator=(this S &, const S &) = default;
};
static_assert(std::is_trivially_copy_assignable_v<S>);
static_assert(std::is_nothrow_copy_assignable_v<S>);
int main() { return 42; }
