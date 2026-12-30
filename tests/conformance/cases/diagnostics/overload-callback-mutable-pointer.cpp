/* cf-test
purpose = "Reject a constructor needing a mutable reference to a converted pointer."
clauses = ["dcl.init.ref", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*&p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
