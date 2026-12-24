/* cf-test
purpose = "Apply the parameter attribute on the final overrider."
clauses = ["basic.indet", "dcl.attr.indet", "expr.call", "class.virtual"]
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
  virtual int f(S s) { return 42; }
};
struct B : A {
  int f(S s [[indeterminate]]) override { return 1; }
};
int main() {
  B b;
  A &a = b;
  return a.f(S());
}
