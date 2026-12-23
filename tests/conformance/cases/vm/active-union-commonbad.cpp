/* cf-test
purpose = "Reject reading beyond the common initial sequence"
clauses = ["class.union","basic.life","class.mem"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  int x;
  int y;
};
struct B {
  int i;
  float j;
};
union V {
  A a;
  B b;
};
int main() {
  V v{{42, 1}};
  return v.b.j; // cf-fail
}
