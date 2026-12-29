/* cf-test
purpose = "Resolve an alias for a namespace nested two levels deep."
clauses = ["dcl.meaning", "namespace.alias"]
mode = "run"
result = 42
*/
namespace N {
namespace A {
using T = int;
int f(T);
} // namespace A
} // namespace N
namespace Q = N::A;
int Q::f(T x) { return x; }
int main() { return Q::f(42); }
