/* cf-test
purpose = "Chain calls to qualified base assignment by reference."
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
  d.B::operator=(e.B::operator=(e));
  return d.n + d.x;
}
