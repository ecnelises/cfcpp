/* cf-test
purpose = "Uninitialized bits in dynamic storage remain indeterminate in all three drafts."
clauses = ["class.bit","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  unsigned x : 3, y : 5;
};
int main() {
  auto p = new S;
  p->x = 2;
  return p->y; // cf-fail
}
