/* cf-test
purpose = "Mark the otherwise uninitialized members of an automatic object."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int main() {
  T x [[indeterminate]];
  return x.n; // cf-fail
}
