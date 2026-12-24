/* cf-test
purpose = "Take a parameter attribute from the first declaration of the addressed function."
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
int f(S s [[indeterminate]]);
int f(S q) { return 42; }
int main() { return (&f)(S()); }
