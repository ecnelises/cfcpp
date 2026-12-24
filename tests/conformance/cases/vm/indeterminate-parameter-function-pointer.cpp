/* cf-test
purpose = "Preserve the declared parameter property in an indirect call."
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
int main() {
  auto p = get;
  return p(T());
}
