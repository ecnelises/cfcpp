/* cf-test
purpose = "Preserve the exception specification after parsing an unqualified parameter type."
clauses = ["basic.scope.namespace", "except.spec"]
mode = "run"
result = 42
*/
namespace N {
using X = int;
int f(X);
} // namespace N
int N::f(X n) noexcept(false) { return n; }
int main() { return N::f(42); }
