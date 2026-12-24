/* cf-test
purpose = "Preserve the selected byte in a prvalue conditional."
clauses = ["basic.indet", "expr.cond"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  auto z = true ? x : static_cast<unsigned char>(42);
  return z; // cf-fail
}
