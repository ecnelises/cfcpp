/* cf-test
purpose = "Writing a field does not initialize a disjoint field of the same storage unit."
clauses = ["class.bit","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned x : 3, y : 5;
};
int main() {
  S s;
  s.x = 2;
  return s.y; // cf-fail
}
