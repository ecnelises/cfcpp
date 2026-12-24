/* cf-test
purpose = "Use the original storage category when activating a union member."
clauses = ["basic.indet", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  int i, j;
};
union U {
  S x;
  int n;
};
int main() {
  U u [[indeterminate]];
  u.x.i = 42;
  return u.x.j; // cf-fail
}
