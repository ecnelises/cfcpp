/* cf-test
purpose = "A named call also respects hiding of implicit assignments."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct B {
  int i;
};
struct D : B {
  int j;
};
int main() {
  D d{{10}, 22};
  B b{20};
  d.operator=(b); // cf-fail
  return d.i + d.j;
}
