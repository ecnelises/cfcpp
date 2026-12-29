/* cf-test
purpose = "Find a function for the default argument at the definition."
clauses = ["basic.scope.namespace", "dcl.fct.default"]
mode = "run"
result = 42
*/
namespace N {
int init() { return 42; }
int f(int);
} // namespace N
int N::f(int x = init()) { return x; }
int main() { return N::f(); }
