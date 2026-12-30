/* cf-test
purpose = "Exclude explicit constructors while checking parameter viability."
clauses = ["class.conv.ctor", "over.match.copy"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  explicit C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
