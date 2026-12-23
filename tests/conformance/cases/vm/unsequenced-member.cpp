/* cf-test
purpose = "Unsequenced modification and read of the same data member conflict."
clauses = ["intro.memory","intro.execution"]
mode = "vm-ub"
code = "E.vm.ub.unsequenced"
*/
struct A {
  int n;
};
int main() {
  A a{21};
  return a.n++ + a.n; // cf-fail
}
