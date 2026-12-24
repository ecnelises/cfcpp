/* cf-test
purpose = "Propagate the first declaration attribute to the definition."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get(T a [[indeterminate]]);
int get(T x) {
  return x.n; // cf-fail
}
int main() { return get(T()); }
