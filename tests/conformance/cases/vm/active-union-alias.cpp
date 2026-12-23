/* cf-test
purpose = "Reject a retained pointer to a member displaced by a new variant"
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
  int *p = &u.a;
  u.b = 7;
  return *p; // cf-fail
}
