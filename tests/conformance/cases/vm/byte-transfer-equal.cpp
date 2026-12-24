/* cf-test
purpose = "Equal operands do not remove the need for an initialized value."
clauses = ["basic.indet", "expr.eq"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  return x == x; // cf-fail
}
