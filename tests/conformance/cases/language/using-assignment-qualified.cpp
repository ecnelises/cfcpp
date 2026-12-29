/* cf-test
purpose = "Explicit qualification bypasses hiding without a using-declaration."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
  int i;
};
struct D : B {
  int j;
};
int main() {
  D d{{10}, 22};
  B b{20};
  d.B::operator=(b);
  return d.i + d.j;
}
