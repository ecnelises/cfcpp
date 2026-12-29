/* cf-test
purpose = "Assign only the base from a temporary."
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
  d = B{20};
  return d.i + d.j;
}
