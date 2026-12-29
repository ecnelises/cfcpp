/* cf-test
purpose = "Deduce a class from a constructor spelling an empty list with an alias."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T = int> struct C {
  int n;
  C(V) : n(T(42)) {}
};
int main() { return C{}.n; }
