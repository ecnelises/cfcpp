/* cf-test
purpose = "Retain indeterminate storage for an annotated local."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  int x [[indeterminate]];
  return x; // cf-fail
}
