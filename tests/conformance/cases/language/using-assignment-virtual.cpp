/* cf-test
purpose = "Apply the receiver adjustment to a virtual base."
clauses = ["namespace.udecl", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : virtual B {
  using B::operator=;
  int x;
};
int main() {
  D d;
  d.x = 20;
  d = B{22};
  return d.x + d.n;
}
