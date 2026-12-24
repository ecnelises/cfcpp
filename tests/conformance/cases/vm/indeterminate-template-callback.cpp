/* cf-test
purpose = "Exclude attributes on callback parameters from the enclosing parameter."
clauses = ["basic.indet", "dcl.attr.indet", "temp.over.link"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  int n;
  S() {}
};
template <class T> int get(T s [[acme::args(a, indeterminate)]]);
template <class U> int get(U x) {
  return x.n; // cf-fail
}
int main() { return get(S()); }
