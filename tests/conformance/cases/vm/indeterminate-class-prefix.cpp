/* cf-test
purpose = "Apply the attribute through a user-provided constructor."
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
  [[indeterminate]] T x{};
  return x.n; // cf-fail
}
