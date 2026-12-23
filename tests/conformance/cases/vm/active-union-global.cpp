/* cf-test
purpose = "Enforce the activity recorded for a statically initialized union"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
U x{42};
int main() {
  return x.b; // cf-fail
}
