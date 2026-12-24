/* cf-test
purpose = "Keep unrelated formals independent of the attribute."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get(T a [[indeterminate]], T x) {
  return x.n; // cf-fail
}
int main() { return get(T(), T()); }
