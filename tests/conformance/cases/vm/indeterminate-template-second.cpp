/* cf-test
purpose = "Preserve the second parameter attribute and its default argument at the same time."
clauses = ["basic.indet", "dcl.attr.indet", "temp.over.link"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  int n;
  S() {}
};
template <class T> int get(T v, [[maybe_unused, indeterminate]] S = S());
template <class U> int get(U a, S x) {
  return a + x.n; // cf-fail
}
int main() { return get(42); }
