/* cf-test
purpose = "Overwriting part of an indeterminate byte with an erroneous field changes only that field."
clauses = ["basic.indet", "class.bit", "dcl.attr.indet"]
years = [26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  [[indeterminate]] S s;
  unsigned char x;
  s.a = x;
  return s.a; // cf-fail
}
