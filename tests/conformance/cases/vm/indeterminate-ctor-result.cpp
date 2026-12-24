/* cf-test
purpose = "Account for a hidden result pointer before an attributed argument."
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
struct R {
  int value;
};
R f(S s [[indeterminate]]) { return {42}; }
int main() {
  auto p = f;
  return p(S()).value;
}
