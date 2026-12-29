/* cf-test
purpose = "A leading type cannot use the later declarator qualifier."
clauses = ["basic.scope.namespace"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {
using X = int;
int f();
} // namespace N
X N::f() { return 42; } // cf-fail
int main() { return N::f(); }
