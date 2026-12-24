/* cf-test
purpose = "An explicit conversion to signed char uses the byte value."
clauses = ["basic.indet", "conv.integral"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  signed char y = static_cast<signed char>(x); // cf-fail
  return 42;
}
