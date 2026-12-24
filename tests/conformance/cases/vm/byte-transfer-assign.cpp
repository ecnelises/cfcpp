/* cf-test
purpose = "Diagnose the assigned value when it is later promoted."
clauses = ["basic.indet", "conv.lval"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x, y = 0;
  y = x;
  return y; // cf-fail
}
