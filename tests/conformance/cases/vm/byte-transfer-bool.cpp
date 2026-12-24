/* cf-test
purpose = "Conversion to bool is a numeric use."
clauses = ["basic.indet", "conv.bool"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  bool b = x; // cf-fail
  return b ? 1 : 42;
}
