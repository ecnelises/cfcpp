/* cf-test
purpose = "Use indeterminate storage for a by-value parameter with an uninitialized field."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get(T x [[indeterminate]]) {
  return x.n; // cf-fail
}
int main() { return get(T()); }
