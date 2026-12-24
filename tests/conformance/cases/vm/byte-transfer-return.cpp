/* cf-test
purpose = "A result object can carry the unknown byte into its caller."
clauses = ["basic.indet", "stmt.return"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
unsigned char f() {
  unsigned char v;
  return v;
}
int main() {
  unsigned char y = f();
  return y; // cf-fail
}
