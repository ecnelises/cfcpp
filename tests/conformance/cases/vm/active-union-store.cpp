/* cf-test
purpose = "Assignment through a separate pointer does not implicitly create a union member"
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
  int *p = &u.b;
  *p = 7; // cf-fail
  return u.b;
}
