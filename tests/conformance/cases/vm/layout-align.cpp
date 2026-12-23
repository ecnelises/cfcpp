/* cf-test
purpose = "Different alignment requirements stop the common sequence before the first member."
clauses = ["class.mem","class.union","basic.align"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  alignas(8) int first;
  int second;
};
struct B {
  int x;
  int y;
};
union U {
  A a;
  B b;
};
int main() {
  U u{{41, 1}};
  return u.b.x; // cf-fail
}
