/* cf-test
purpose = "Choose argument storage according to the function pointer at the call."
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
int f(S s) { return 42; }
int g(S s [[indeterminate]]) { return 0; }
int main() {
  auto p = f;
  p = g;
  return p(S());
}
