/* cf-test
purpose = "Keep derived move in the named overload set."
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
  D &r = d.operator=(D{{15}, 27});
  return d.i + d.j;
}
