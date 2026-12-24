/* cf-test
purpose = "Diagnose the first conversion to a wider integer."
clauses = ["basic.indet", "expr.static.cast"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  auto y = static_cast<unsigned char>(x);
  int n = static_cast<int>(y); // cf-fail
  return n;
}
