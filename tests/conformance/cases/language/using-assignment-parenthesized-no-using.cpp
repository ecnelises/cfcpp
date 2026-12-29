/* cf-test
purpose = "Qualified calls with parentheses require no using-declaration."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  int x;
};
int main() {
  D d{{0}, 22}, e{{20}, 99};
  (d.B::operator=)(e);
  return d.n + d.x;
}
