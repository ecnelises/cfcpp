/* cf-test
purpose = "Use a namespace-qualified alias for void."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
namespace A {
using V = void;
}
template<class T> int f(A::V) { return T(42); }
int main() { return f<int>(); }
