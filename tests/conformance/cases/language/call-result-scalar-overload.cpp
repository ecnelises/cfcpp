/* cf-test
purpose = "Prefer an overload accepting a cv-unqualified scalar."
clauses = ["expr.call", "expr.type"]
mode = "run"
result = 42
*/
#include <type_traits>
const int f() { return 0; }
int g(int &&) { return 42; }
int g(const int &&) { return 1; }
int main() { return g(f()); }
