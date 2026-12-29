/* cf-test
purpose = "Discard top-level const in the parameter type list."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
#include <type_traits>
typedef int Op(const int);
static_assert(std::is_same_v<Op, int(int)>);
static_assert(std::is_function_v<Op>);
int main() { return 42; }
