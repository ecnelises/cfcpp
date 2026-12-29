/* cf-test
purpose = "Find a function in a trailing decltype expression."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
int g();
int f();
} // namespace N
auto N::f() -> decltype(g()) { return 42; }
int main() { return N::f(); }
