/* cf-test
purpose = "Aggregate initialization must not zero a class element before its user-provided constructor."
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
struct S {
  T t;
};
int main() {
  S s{};
  return s.t.n; // cf-fail
}
