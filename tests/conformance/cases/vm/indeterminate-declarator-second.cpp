/* cf-test
purpose = "Preserve an attribute on a later declarator."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  int x = 42, y [[indeterminate]];
  return y; // cf-fail
}
