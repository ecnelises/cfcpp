/* cf-test
purpose = "The implicit default constructor does not write an automatic scalar member."
clauses = ["basic.indet","dcl.init"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct X {
  int n;
};
int main() {
  X x;
  return x.n; // cf-fail
}
