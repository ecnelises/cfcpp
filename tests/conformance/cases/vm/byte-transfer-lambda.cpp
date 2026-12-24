/* cf-test
purpose = "A by-value lambda parameter retains the state of its argument."
clauses = ["basic.indet", "expr.call"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
int main() {
  auto f = [](unsigned char c) { return c; };
  unsigned char x;
  auto z = f(x);
  return z; // cf-fail
}
