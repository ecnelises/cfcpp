/* cf-test
purpose = "Different second field widths end the common initial sequence inside a byte."
clauses = ["class.bit","class.mem","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  unsigned k : 3;
  unsigned x : 6;
};
struct B {
  unsigned head : 3;
  unsigned tail : 5;
};
union Both {
  A a;
  B b;
};
int main() {
  Both u{{2, 7}};
  return u.b.tail; // cf-fail
}
