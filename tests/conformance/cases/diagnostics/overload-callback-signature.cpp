/* cf-test
purpose = "Reject a merely convertible function argument type during signature selection."
clauses = ["over.match.copy", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(short)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
