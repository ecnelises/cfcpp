/* cf-test
purpose = "Read an inactive member that has the same type and address as the active one"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
int main() {
  U u{42};
  return u.b; // cf-fail
}
