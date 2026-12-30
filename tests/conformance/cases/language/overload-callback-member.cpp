/* cf-test
purpose = "Resolve an overloaded member address against a constructor parameter."
clauses = ["over.over", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int)) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
