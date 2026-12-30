/* cf-test
purpose = "Strip the qualifier and explicit arguments independently of the surrounding parentheses."
clauses = ["temp.fct", "temp.expl.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> T f(T);
}
template<> int(N::f<int>)(int n) { return n; }
int main() { return N::f(42); }
