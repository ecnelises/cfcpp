/* cf-test
purpose = "Unnamed nonzero padding cannot separate adjacent bit-fields into distinct locations."
clauses = ["intro.memory","intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct S {
  unsigned a : 4;
  unsigned : 3;
  unsigned b : 6;
};
int main() {
  S s{2, 40};
  return s.a++ + s.b; // cf-fail
}
