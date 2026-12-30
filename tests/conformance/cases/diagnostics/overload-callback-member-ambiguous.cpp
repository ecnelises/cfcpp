/* cf-test
purpose = "Reject indistinguishable constructors selecting different member addresses."
clauses = ["over.over", "over.match.copy"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(void (A::*)());
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); } // cf-fail
