/* cf-test
purpose = "Resolve a trailing return alias after the qualified name."
clauses = ["basic.scope.namespace", "dcl.fct"]
mode = "run"
result = 42
*/
namespace N {
using R = int;
R f();
} // namespace N
auto N::f() -> R { return 42; }
int main() { return N::f(); }
