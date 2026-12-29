/* cf-test
purpose = "Name the inherited assignment directly on the derived object."
clauses = ["namespace.udecl", "class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int i;
};
struct D : B {
  using B::operator=;
  int j;
};
int main() {
  D d{{10}, 22};
  B b{20};
  d.operator=(b);
  return d.i + d.j;
}
