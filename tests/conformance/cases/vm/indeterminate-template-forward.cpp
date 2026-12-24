/* cf-test
purpose = "Retain the first template declaration attribute after renaming parameters."
clauses = ["basic.indet", "dcl.attr.indet", "temp.over.link"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  int n;
  S() {}
};
template <class T> int get(T s [[indeterminate]]);
template <class U> int get(U x) {
  return x.n; // cf-fail
}
int main() { return get(S()); }
