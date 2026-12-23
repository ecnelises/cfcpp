/* cf-test
purpose = "A zero-width unnamed field terminates a common sequence when the other class has no such field."
clauses = ["class.bit","class.mem","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  unsigned a : 4;
  unsigned : 0;
  unsigned x : 4;
};
struct B {
  unsigned b : 4;
  unsigned y : 4;
};
union U {
  A a;
  B b;
};
int main() {
  U u{{2, 3}};
  return u.b.y; // cf-fail
}
