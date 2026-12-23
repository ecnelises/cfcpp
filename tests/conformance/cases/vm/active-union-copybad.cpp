/* cf-test
purpose = "A trivial union copy leaves the other members inactive at the destination"
clauses = ["class.union","basic.life","class.copy.ctor"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union U {
  int a;
  int b;
};
int main() {
  U u{.b = 42};
  U v = u;
  return v.a; // cf-fail
}
