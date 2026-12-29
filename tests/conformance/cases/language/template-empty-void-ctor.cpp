/* cf-test
purpose = "Call a constructor template with a fixed empty parameter list."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
struct C {
  int n;
  template<class T = int> C(V) : n(T(42)) {}
};
int main() { return C{}.n; }
