/* cf-test
purpose = "Keep ordinary parameter storage erroneous during indirect construction."
clauses = ["basic.indet", "dcl.attr.indet", "expr.call"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  int n;
  S() {
    int r = n; // cf-fail
  }
};
int f(S s) { return 42; }
int main() {
  auto p = f;
  return p(S());
}
