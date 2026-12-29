/* cf-test
purpose = "Retain the base receiver across parentheses around a member function."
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
  D d{{0}, 22}, e{{20}, 45};
  (d.B::operator=)(e);
  return d.n + d.x;
}
