/* cf-test
purpose = "Include preceding arguments when selecting attributed storage."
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
int f(int a, S s [[indeterminate]]) { return a; }
int main() {
  auto p = f;
  return p(42, S());
}
