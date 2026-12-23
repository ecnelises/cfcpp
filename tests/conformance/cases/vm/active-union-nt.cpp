/* cf-test
purpose = "Assignment does not start the lifetime of a variant with nontrivial default construction"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  int x;
  A() : x(1) {}
};
union V {
  A a;
  int i;
};
int main() {
  V v{.i = 41};
  v.a.x = 42; // cf-fail
  return v.a.x;
}
