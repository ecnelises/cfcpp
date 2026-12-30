/* cf-test
purpose = "Select the static overload for a plain pointer in a mixed set."
clauses = ["over.over", "class.static.mfct"]
mode = "run"
result = 42
*/
struct A {
  static int f(int a) { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
