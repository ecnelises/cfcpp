/* cf-test
purpose = "A memory location can span more than one bit-field storage unit."
clauses = ["intro.memory","intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct S {
  unsigned a : 31;
  unsigned b : 21;
};
int main() {
  S s{2, 40};
  return s.a++ + s.b; // cf-fail
}
