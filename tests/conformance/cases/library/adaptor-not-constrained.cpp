/* cf-test
purpose = "A non-const member is not invocable through a const object after negation"
clauses = ["func.not.fn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  bool check(int) { return true; }
};
using F = decltype(std::not_fn(&X::check));
static_assert(std::is_invocable_v<F, X &, int>);
static_assert(!std::is_invocable_v<F, const X &, int>);
int main() { return 42; }
