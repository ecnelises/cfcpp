/* cf-test
purpose = "Mark a by-value explicit parameter after the implicit object."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
struct X {
  int get(T x [[indeterminate]]) {
    return x.n; // cf-fail
  }
};
int main() { return X{}.get(T()); }
