/* cf-test
purpose = "Deduce a converting constructor template from an overloaded member address."
clauses = ["temp.deduct.call", "class.conv.ctor"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  template<class T> C(T (A::*p)(T) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
