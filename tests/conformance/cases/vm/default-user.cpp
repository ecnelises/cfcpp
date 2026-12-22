/* cf-test
purpose = "Calling a user-provided constructor with braces does not implicitly zero scalar members."
clauses = ["basic.indet","dcl.init"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int main() {
  T t{};
  return t.n; // cf-fail
}
