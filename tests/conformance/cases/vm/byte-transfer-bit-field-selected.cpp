/* cf-test
purpose = "Preserve the state through a conditional bit-field load."
clauses = ["basic.indet", "class.bit", "expr.cond"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned char a : 2, b : 6;
};
int main() {
  S s;
  s.a = 3;
  unsigned char y = false ? s.a : s.b;
  return y; // cf-fail
}
