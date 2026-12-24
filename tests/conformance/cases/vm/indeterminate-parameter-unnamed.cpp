/* cf-test
purpose = "Keep a first declaration attribute on an unnamed parameter."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get([[indeterminate]] T);
int get(T x) {
  return x.n; // cf-fail
}
int main() { return get(T()); }
