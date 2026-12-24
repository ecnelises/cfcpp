/* cf-test
purpose = "Select attributed storage before an indirect argument constructor."
clauses = ["basic.indet", "dcl.attr.indet", "expr.call"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  int n;
  S() {
    int r = n; // cf-fail
  }
};
int f(S s [[indeterminate]]) { return 42; }
int main() {
  auto p = f;
  return p(S());
}
