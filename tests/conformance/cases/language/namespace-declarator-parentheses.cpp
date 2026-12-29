/* cf-test
purpose = "Parenthesizing a qualified declarator-id preserves the scope of its suffix."
clauses = ["basic.scope.namespace", "dcl.meaning"]
mode = "run"
result = 42
*/
namespace N {
using T = int;
int f(T);
} // namespace N
int(N::f)(T n) { return n; }
int main() { return N::f(42); }
