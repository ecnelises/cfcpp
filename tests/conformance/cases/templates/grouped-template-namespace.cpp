/* cf-test
purpose = "Match an enclosing namespace definition against the declaration in its namespace."
clauses = ["temp.fct", "namespace.def"]
mode = "run"
result = 42
*/
namespace N {
template<class T> T f(T);
}
template<class U> U(N::f)(U n) { return n; }
int main() { return N::f(42); }
