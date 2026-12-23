/* cf-test
purpose = "Start both enclosing union members on a nested subscript assignment"
clauses = ["class.union","basic.life","expr.sub"]
mode = "run"
result = 42
hosted = false
*/
union A {
  int x;
  int y[4];
};
struct B {
  A a;
};
union C {
  B b;
  int k;
};
int main() {
  C c{.k = 1};
  c.b.a.y[3] = 42;
  return c.b.a.y[3];
}
