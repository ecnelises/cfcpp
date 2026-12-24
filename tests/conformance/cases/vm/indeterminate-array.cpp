/* cf-test
purpose = "Use the storage category of the containing array."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  int a [[indeterminate]][3];
  a[0] = 42;
  return a[1]; // cf-fail
}
