/* cf-test
purpose = "Diagnose promotion after a permitted byte initialization."
clauses = ["basic.indet", "dcl.init"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  unsigned char y = x;
  return y; // cf-fail
}
