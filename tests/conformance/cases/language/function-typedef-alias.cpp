/* cf-test
purpose = "Check that an alias declaration yields the same function type."
clauses = ["dcl.typedef", "dcl.fct"]
mode = "run"
result = 42
*/
#include <type_traits>
using Op = int(int);
static_assert(std::is_same_v<Op, int(int)>);
static_assert(std::is_function_v<Op>);
int main() { return 42; }
