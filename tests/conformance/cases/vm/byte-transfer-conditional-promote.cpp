/* cf-test
purpose = "A conditional whose other arm is int promotes the selected byte."
clauses = ["basic.indet", "expr.cond"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  auto z = true ? x : 42; // cf-fail
  return 42;
}
