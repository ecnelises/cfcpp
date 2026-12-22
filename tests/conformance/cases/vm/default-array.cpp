/* cf-test
purpose = "Value initialization of array elements with user-provided constructors can leave bytes unreadable."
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
  T a[2]{};
  return a[1].n; // cf-fail
}
