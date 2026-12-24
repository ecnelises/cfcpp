/* cf-test
purpose = "Preserve the right operand of a comma expression until use."
clauses = ["basic.indet", "expr.comma"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  unsigned char z = (0, x);
  return z; // cf-fail
}
