/* cf-test
purpose = "Carry byte state through an indirect call and return."
clauses = ["basic.indet", "expr.call"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
unsigned char f(unsigned char b) { return b; }
int main() {
  auto p = f;
  unsigned char x;
  auto z = p(x);
  return z; // cf-fail
}
