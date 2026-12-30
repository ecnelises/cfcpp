/* cf-test
purpose = "Convert the selected base member pointer to a derived member pointer."
clauses = ["over.over", "conv.mem"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};
struct D : A {};

struct C {
  int n;
  C(int (D::*p)(int) const) : n((D{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
