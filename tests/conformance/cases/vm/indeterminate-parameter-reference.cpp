/* cf-test
purpose = "Do not change the storage of an object bound to a reference parameter."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct T {
  int n;
  T() {}
};
int get(T &x [[indeterminate]]) {
  return x.n; // cf-fail
}
int main() {
  T x;
  return get(x);
}
