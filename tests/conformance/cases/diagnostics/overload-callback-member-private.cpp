/* cf-test
purpose = "Reject a private member selected by the constructor parameter."
clauses = ["over.over", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); } // cf-fail
