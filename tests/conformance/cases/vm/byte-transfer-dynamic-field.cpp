/* cf-test
purpose = "An unknown dynamic byte copied to a local bit field stays indeterminate."
clauses = ["basic.indet", "expr.new", "class.bit"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  S s{2, 5};
  auto p = new unsigned char;
  s.b = *p;
  delete p;
  return s.b; // cf-fail
}
