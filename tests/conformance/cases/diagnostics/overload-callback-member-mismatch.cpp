/* cf-test
purpose = "Reject a callback requiring different member qualifiers."
clauses = ["over.over", "expr.mptr.oper"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) volatile) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); } // cf-fail
