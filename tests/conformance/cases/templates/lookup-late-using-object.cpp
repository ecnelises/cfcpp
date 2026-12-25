/* cf-test
purpose = "A later using-declaration cannot replace an ordinary variable binding in a template"
clauses = ["temp.res", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace Source { int n = 0; }
int n = 42;
namespace N {
template<class T> int f(T) { return n; }
using Source::n;
}
int main() { return N::f(0); }
