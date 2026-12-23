/* cf-test
purpose = "Application of a pointer to member checks which variant it denotes"
clauses = ["class.union","basic.life","expr.mptr.oper"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
int read(U &u, int U::*p) {
  return u.*p; // cf-fail
}
int main() {
  U u{42};
  return read(u, &U::b);
}
