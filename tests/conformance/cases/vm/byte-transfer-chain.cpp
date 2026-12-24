/* cf-test
purpose = "An assignment expression retains the unknown byte value."
clauses = ["basic.indet", "conv.lval"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x, y, z;
  z = (y = x);
  return z; // cf-fail
}
