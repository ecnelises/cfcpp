/* cf-test
purpose = "Copy a field value without observing neighboring bits."
clauses = ["basic.indet", "class.bit"]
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
  S s;
  s.b = s.a;
  s.a = 2;
  return s.b; // cf-fail
}
