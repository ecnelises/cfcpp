/* cf-test
purpose = "Keep a leading return type in the lexical scope and the parameter in the target scope."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
using T = long;
namespace N {
using T = int;
long f(T);
} // namespace N
T N::f(T x) { return x; }
int main() { return int(N::f(42)); }
