/* cf-test
purpose = "Admit a conversion template with explicit false in a function call."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <type_traits>
struct S {
  template <class T> explicit(false) operator T() const { return 42; }
};
static_assert(std::is_convertible_v<S, int>);
int f(int n) { return n; }
int main() { return f(S{}); }
