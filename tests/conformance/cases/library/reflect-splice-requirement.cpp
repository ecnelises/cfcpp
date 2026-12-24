/* cf-test
purpose = "An invalid type splice in a requirement fails substitution"
clauses = ["dcl.type.splice", "expr.prim.req"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <info R>
concept CanName = requires { typename[:R:]; };
static_assert(CanName<^^int> && !CanName<^^::>);
int main() { return 42; }
