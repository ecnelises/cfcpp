/* cf-test
purpose = "Apply a leading attribute to a block variable."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  [[indeterminate]] int x;
  return x; // cf-fail
}
