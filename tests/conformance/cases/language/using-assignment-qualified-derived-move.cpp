/* cf-test
purpose = "Move from a derived xvalue through an explicit base qualifier."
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
  d.B::operator=(static_cast<D &&>(e));
  return d.n + d.x;
}
