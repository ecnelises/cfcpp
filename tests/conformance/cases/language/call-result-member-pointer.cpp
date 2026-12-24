/* cf-test
purpose = "Adjust a call made through a pointer to member."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  const int f() { return 42; }
};
auto f = &X::f;
static_assert(std::is_same_v<decltype((X{}.*f)()), int>);
int main() { return (X{}.*f)(); }
