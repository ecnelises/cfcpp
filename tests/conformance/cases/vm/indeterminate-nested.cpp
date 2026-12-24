/* cf-test
purpose = "Preserve indeterminate storage through nested member accesses."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
struct Z {
  T x;
};
int main() {
  Z z [[indeterminate]];
  return z.x.n; // cf-fail
}
