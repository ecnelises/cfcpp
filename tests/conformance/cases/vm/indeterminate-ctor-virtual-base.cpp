/* cf-test
purpose = "Keep an unannotated override independent of its base declaration."
clauses = ["basic.indet", "dcl.attr.indet", "expr.call", "class.virtual"]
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
struct A {
  virtual int f(S s [[indeterminate]]) { return 42; }
};
struct B : A {
  int f(S s) override { return 1; }
};
int main() {
  B b;
  A &a = b;
  return a.f(S());
}
