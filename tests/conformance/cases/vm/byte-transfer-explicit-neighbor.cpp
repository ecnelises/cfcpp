/* cf-test
purpose = "Writing erroneous bits never initializes or converts neighboring bits."
clauses = ["basic.indet", "class.bit", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  [[indeterminate]] S s;
  unsigned char x;
  s.a = x;
  return s.b; // cf-fail
}
