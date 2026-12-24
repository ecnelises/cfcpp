/* cf-test
purpose = "Exclude char8_t even when it shares the IR representation of unsigned char."
clauses = ["basic.indet", "conv.integral"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  char8_t x;
  unsigned char y = x; // cf-fail
  return 42;
}
