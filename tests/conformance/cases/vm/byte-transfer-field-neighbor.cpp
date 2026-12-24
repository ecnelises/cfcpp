/* cf-test
purpose = "A neighboring indeterminate field cannot override the selected erroneous bits."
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
  auto p = new unsigned char;
  s.a = *p;
  delete p;
  return s.b; // cf-fail
}
