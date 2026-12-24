/* cf-test
purpose = "Classify an uninitialized discarded volatile read."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  volatile int n [[indeterminate]];
  n; // cf-fail
  return 42;
}
