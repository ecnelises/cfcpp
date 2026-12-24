/* cf-test
purpose = "Accept a declaration as the substatement controlled by an if statement."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int main() {
  if (true) {
    T n [[indeterminate]];
    return n.n; // cf-fail
  }
  return 42;
}
