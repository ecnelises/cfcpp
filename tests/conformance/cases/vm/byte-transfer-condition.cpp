/* cf-test
purpose = "An uninitialized byte cannot select an arm."
clauses = ["basic.indet", "expr.cond"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  return x ? 42 : 0; // cf-fail
}
