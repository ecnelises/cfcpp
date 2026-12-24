/* cf-test
purpose = "Preserve the const type of a class prvalue."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int n;
};
const X f() { return {42}; }
static_assert(std::is_same_v<decltype(f()), const X>);
int main() { return f().n; }
