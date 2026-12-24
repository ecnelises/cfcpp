/* cf-test
purpose = "An erroneous byte in a field of dynamic storage retains its category."
clauses = ["basic.indet", "expr.new", "class.bit"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  auto p = new S;
  unsigned char x;
  p->a = x;
  return p->a; // cf-fail
}
