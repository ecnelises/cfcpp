/* cf-test
purpose = "A defaulted constructor does not zero a default-initialized automatic member."
clauses = ["basic.indet","dcl.init"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct T {
  int n;
  T() = default;
};
int main() {
  T t;
  return t.n; // cf-fail
}
