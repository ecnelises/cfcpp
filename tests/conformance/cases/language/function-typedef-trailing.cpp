/* cf-test
purpose = "Resolve a trailing return type in parameter scope."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
#include <type_traits>
typedef auto Op(int n) -> decltype(n);
static_assert(std::is_same_v<Op, int(int)>);
static_assert(std::is_function_v<Op>);
int main() { return 42; }
