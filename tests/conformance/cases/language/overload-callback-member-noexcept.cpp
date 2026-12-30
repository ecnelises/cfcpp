/* cf-test
purpose = "Match a non-throwing member pointer exactly."
clauses = ["conv.fctptr", "over.over"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const noexcept { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const noexcept) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
