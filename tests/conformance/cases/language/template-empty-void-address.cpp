/* cf-test
purpose = "Deduce a function specialization from a zero-argument pointer target."
clauses = ["dcl.fct", "over.over"]
mode = "run"
result = 42
*/
using V = void;
template<class T> T f(V) { return T(42); }
int main() {
  int (*p)() = f;
  return p();
}
