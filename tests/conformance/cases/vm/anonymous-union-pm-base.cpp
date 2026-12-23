/* cf-test
purpose = "Preserve activity checks through member pointer base adjustment."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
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
  v.i = 42;
  int D::*p = &B::j;
  return v.*p; // cf-fail
}
