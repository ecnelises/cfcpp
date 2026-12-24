/* cf-test
purpose = "Accept the attribute before the parameter type."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get([[indeterminate]] T x) {
  return x.n; // cf-fail
}
int main() { return get(T()); }
