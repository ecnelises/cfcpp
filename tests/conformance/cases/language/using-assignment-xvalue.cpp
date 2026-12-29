/* cf-test
purpose = "Pass an xvalue to an explicit call of the inherited operator."
clauses = ["namespace.udecl"]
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
  B b{20};
  d.operator=(static_cast<B &&>(b));
  return d.i + d.j;
}
