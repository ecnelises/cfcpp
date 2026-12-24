/* cf-test
purpose = "Apply scalar result adjustment to a member function."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  const int f() { return 42; }
};
static_assert(std::is_same_v<decltype(X{}.f()), int>);
int main() { return X{}.f(); }
