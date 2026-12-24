/* cf-test
purpose = "Use the attribute at the call through a member pointer."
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
struct A {
  int f(S s [[indeterminate]]) { return 42; }
};
int main() {
  auto p = &A::f;
  A a;
  return (a.*p)(S());
}
