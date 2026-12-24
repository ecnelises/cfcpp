/* cf-test
purpose = "Select an explicitly indeterminate bit field amid erroneous bits."
clauses = ["basic.indet", "class.bit", "dcl.attr.indet"]
years = [26]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  S s;
  [[indeterminate]] unsigned char x;
  s.a = x;
  return s.a; // cf-fail
}
