/* cf-test
purpose = "Check the inner discriminator within a containing named union."
clauses = ["class.union.anon","class.union"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int i;
  union {
    int a;
    int b;
  };
};
int main() {
  U u;
  u.b = 42;
  int U::*p = &U::a;
  return u.*p; // cf-fail
}
