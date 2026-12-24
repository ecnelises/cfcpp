/* cf-test
purpose = "Preserve the selected byte in a glvalue conditional."
clauses = ["basic.indet", "expr.cond"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x, y = 1;
  unsigned char z = true ? x : y;
  return z; // cf-fail
}
