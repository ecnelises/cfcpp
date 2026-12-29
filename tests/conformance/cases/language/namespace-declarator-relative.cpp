/* cf-test
purpose = "Resolve a relative qualifier inside its enclosing namespace."
clauses = ["dcl.meaning"]
mode = "run"
result = 42
*/
namespace A {
namespace N {
using T = int;
int f(T);
} // namespace N
} // namespace A
namespace A {
int N::f(T x) { return x; }
} // namespace A
int main() { return A::N::f(42); }
