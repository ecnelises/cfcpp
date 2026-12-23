/* cf-test
purpose = "Two initialized regions cannot cover up an uninitialized field crossing the byte boundary."
clauses = ["class.bit","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct X {
  unsigned a : 4, b : 5, c : 4;
};
int main() {
  X x;
  x.a = 3;
  x.c = 2;
  return x.b; // cf-fail
}
