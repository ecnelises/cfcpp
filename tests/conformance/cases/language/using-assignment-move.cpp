/* cf-test
purpose = "Select derived move for a derived temporary."
clauses = ["class.copy.assign"]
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
  D &r = d = D{{15}, 27};
  return d.i + d.j;
}
