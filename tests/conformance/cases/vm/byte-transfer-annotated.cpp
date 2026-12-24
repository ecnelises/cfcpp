/* cf-test
purpose = "Preserve an explicitly indeterminate byte through a return value."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
unsigned char f() {
  [[indeterminate]] unsigned char b;
  return b;
}
int main() {
  auto y = f();
  return y; // cf-fail
}
