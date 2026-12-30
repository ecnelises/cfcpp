/* cf-test
purpose = "Select the non-static overload for a member pointer in a mixed set."
clauses = ["over.over", "class.static.mfct"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const { return a + 1; }
  static int f(double x) { return 1; }
};

struct C {
  int n;
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
