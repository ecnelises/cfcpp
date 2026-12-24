/* cf-test
purpose = "Prefer an overload accepting a const class rvalue."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {};
const X f() { return {}; }
int g(X &&) { return 1; }
int g(const X &&) { return 42; }
int main() { return g(f()); }
