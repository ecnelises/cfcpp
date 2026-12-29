/* cf-test
purpose = "Preserve whole-object copying on an unqualified named call."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22}, e{{20}, 99};
  d.operator=(e);
  d.x -= 77;
  return d.n + d.x;
}
