/* cf-test
purpose = "An unknown automatic byte keeps its original category on the heap."
clauses = ["basic.indet", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  unsigned char x;
  auto p = new unsigned char(x);
  return *p; // cf-fail
}
