/* cf-test
purpose = "A zero multiplier cannot hide a promotion."
clauses = ["basic.indet", "expr.mul"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  return x * 0; // cf-fail
}
