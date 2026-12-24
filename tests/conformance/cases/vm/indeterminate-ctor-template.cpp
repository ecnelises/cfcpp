/* cf-test
purpose = "Select the parameter of an addressed specialization."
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
template <class T> int f(T s [[indeterminate]]) { return 42; }
int main() {
  auto p = &f<S>;
  return p(S());
}
