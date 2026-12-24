/* cf-test
purpose = "Retain the attribute while substituting a template argument."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
template <class U> int get() {
  U n [[indeterminate]];
  return n; // cf-fail
}
int main() { return get<int>(); }
