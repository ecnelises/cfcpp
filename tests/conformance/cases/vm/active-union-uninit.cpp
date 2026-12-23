/* cf-test
purpose = "A default-initialized automatic union does not supply an active second member"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
int main() {
  U u;
  return u.b; // cf-fail
}
