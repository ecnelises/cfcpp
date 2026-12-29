/* cf-test
purpose = "Prefer the namespace alias for the parameter type over a global alias."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
using Value = double;
namespace N {
using Value = int;
int f(Value);
} // namespace N
int N::f(Value n) { return n; }
int main() { return N::f(42); }
