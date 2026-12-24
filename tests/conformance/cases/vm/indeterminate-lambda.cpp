/* cf-test
purpose = "Mark a lambda parameter independently of its closure."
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
  return [](T x [[indeterminate]]) {
    return x.n; // cf-fail
  }(T());
}
