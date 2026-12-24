/* cf-test
purpose = "Preserve a byte from volatile storage until a numeric use."
clauses = ["basic.indet", "conv.lval"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  volatile unsigned char x, y;
  y = x;
  return y; // cf-fail
}
