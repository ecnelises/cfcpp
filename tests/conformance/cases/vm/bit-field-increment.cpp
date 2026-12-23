/* cf-test
purpose = "Postincrement reads the original field and requires it to be initialized."
clauses = ["class.bit","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned x : 3, y : 5;
};
int main() {
  S s;
  s.x = 2;
  s.y++; // cf-fail
  return 0;
}
