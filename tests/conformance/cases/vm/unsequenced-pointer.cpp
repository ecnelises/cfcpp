/* cf-test
purpose = "The same pointer path to a member is tracked across independent operands."
clauses = ["intro.memory","intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct A {
  int n;
};
int main() {
  A s{21};
  A *p = &s;
  return p->n++ + p->n; // cf-fail
}
