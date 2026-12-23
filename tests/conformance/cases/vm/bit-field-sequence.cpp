/* cf-test
purpose = "An update conflicts with an unsequenced read of the next bit-field."
clauses = ["intro.memory","intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct S {
  unsigned a : 4, b : 6;
};
int main() {
  S s{2, 40};
  return s.a++ + s.b; // cf-fail
}
