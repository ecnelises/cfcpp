/* cf-test
purpose = "A byte parameter stays uninitialized until it is used."
clauses = ["basic.indet", "expr.call"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int f(unsigned char y) {
  return y; // cf-fail
}
int main() {
  unsigned char x;
  return f(x);
}
