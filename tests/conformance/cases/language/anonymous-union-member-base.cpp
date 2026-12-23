/* cf-test
purpose = "Adjust a secondary-base member pointer without losing its enclosing union."
clauses = ["class.union.anon","conv.mem"]
mode = "run"
result = 42
*/
struct A {
  int a;
};
struct B {
  int x;
  union {
    int i;
    int j;
  };
};
struct D : A, B {
  int d;
};
int main() {
  D v;
  v.j = 40;
  v.x = 2;
  int D::*p = &B::j;
  return v.*p + v.x;
}
