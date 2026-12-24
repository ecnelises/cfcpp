/* cf-test
purpose = "Apply a declaration attribute to each declarator."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  [[indeterminate]] int x, y;
  return y; // cf-fail
}
