/* cf-test
purpose = "Do not mark adjacent indirect parameters with the same type."
clauses = ["basic.indet", "dcl.attr.indet", "expr.call"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  int n;
  S(int i) : n(i) {}
  S() {
    int r = n; // cf-fail
  }
};
int f(S x [[indeterminate]], S y) { return 42; }
int main() {
  auto p = f;
  return p(S(1), S());
}
