/* cf-test
purpose = "Account for the implicit object and indirect return storage together."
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
  int n;
};
struct A {
  R f(long x, S s [[indeterminate]]) { return {42}; }
};
int main() {
  auto p = &A::f;
  A a;
  return (a.*p)(0, S()).n;
}
