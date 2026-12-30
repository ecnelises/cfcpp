/* cf-test
purpose = "Reject adding a non-throwing member specification."
clauses = ["conv.fctptr", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const noexcept) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); } // cf-fail
