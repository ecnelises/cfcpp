/* cf-test
purpose = "Use an arrow and a base qualifier to name an implicit operator."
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
  D *p = &d;
  p->B::operator=(e);
  return d.n + d.x;
}
