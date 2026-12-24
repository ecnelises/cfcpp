/* cf-test
purpose = "Reject reading a signed char on the right side of a byte assignment."
clauses = ["basic.indet", "conv.integral"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  signed char x;
  unsigned char y = 0;
  y = x; // cf-fail
  return 42;
}
