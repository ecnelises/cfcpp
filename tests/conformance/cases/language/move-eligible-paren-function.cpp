/* cf-test
purpose = "Function references remain lvalues."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int task() { return 42; }
decltype(auto) f(int (&&p)()) { return (p); }
static_assert(std::is_same_v<decltype(f(task)), int (&)()>);
int main() { return 42; }
