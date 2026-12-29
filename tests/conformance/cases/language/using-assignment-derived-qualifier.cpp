/* cf-test
purpose = "Explicitly name the derived class to assign all its state."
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
  d.D::operator=(e);
  d.x -= 77;
  return d.n + d.x;
}
