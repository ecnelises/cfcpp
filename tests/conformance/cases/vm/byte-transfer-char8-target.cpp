/* cf-test
purpose = "Check a conversion to char8_t even when both types use the same bits."
clauses = ["basic.indet", "conv.integral"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  char8_t y = x; // cf-fail
  return 42;
}
