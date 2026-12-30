/* cf-test
purpose = "Copy-initialize a class from an overloaded member address."
clauses = ["over.over", "over.match.copy"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int main() {
  C c = &A::f;
  return c.n;
}
