/* cf-test
purpose = "Do not transfer a vendor attribute to a parameter."
clauses = ["basic.indet", "dcl.attr.indet", "temp.over.link"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  int n;
  S() {}
};
template <class T> int get(T s [[vendor::indeterminate]]);
template <class U> int get(U x) {
  return x.n; // cf-fail
}
int main() { return get(S()); }
