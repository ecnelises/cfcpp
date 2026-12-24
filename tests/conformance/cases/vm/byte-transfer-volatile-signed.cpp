/* cf-test
purpose = "Discarding a volatile signed character still reads its value."
clauses = ["basic.indet", "conv.lval"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  volatile signed char c;
  (void)c; // cf-fail
  return 42;
}
