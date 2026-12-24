/* cf-test
purpose = "A binary operator needs the byte value even when the result is discarded."
clauses = ["basic.indet", "expr.add"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  (void)(x + 0); // cf-fail
  return 42;
}
