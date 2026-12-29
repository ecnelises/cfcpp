/* cf-test
purpose = "Use an unqualified namespace constant in an added default argument."
clauses = ["basic.scope.namespace", "dcl.fct.default"]
mode = "run"
result = 42
*/
namespace N {
constexpr int value = 42;
int f(int);
} // namespace N
int N::f(int x = value) { return x; }
int main() { return N::f(); }
