/* cf-test
purpose = "Compound assignment cannot propagate an uninitialized byte."
clauses = ["basic.indet", "conv.integral"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  x += 0; // cf-fail
  return 42;
}
