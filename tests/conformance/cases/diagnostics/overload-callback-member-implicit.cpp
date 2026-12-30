/* cf-test
purpose = "Reject a non-static member name without an explicit address expression."
clauses = ["over.over", "expr.unary.op"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(A::f); } // cf-fail
