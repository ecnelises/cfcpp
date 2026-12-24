/* cf-test
purpose = "Keep uninitialized bits separate from a written neighbor."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct B {
  unsigned i : 3, j : 5;
};
int main() {
  B b [[indeterminate]];
  b.i = 2;
  return b.j; // cf-fail
}
