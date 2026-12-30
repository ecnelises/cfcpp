/* cf-test
purpose = "Select a callback for a default argument of class type."
clauses = ["over.match.copy", "dcl.fct.default"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c = f) { return c.n; }
int main() { return g(); }
