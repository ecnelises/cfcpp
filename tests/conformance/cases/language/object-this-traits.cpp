/* cf-test
purpose = "Check invocability and ordinary function pointer classification"
clauses = ["dcl.fct","meta.unary.cat","meta.rel"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <type_traits>
struct S {
  int get(this const S &s, int y) { return y; }
};
using F = decltype(&S::get);
static_assert(!std::is_member_function_pointer_v<F>);
static_assert(std::is_same_v<F, int (*)(const S &, int)>);
static_assert(std::is_invocable_v<F, S, int>);
static_assert(!std::is_invocable_v<F, S *, int>);
int main() { return 42; }
