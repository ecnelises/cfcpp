/* cf-test
purpose = "Return the base lvalue that refers to the original subobject."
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
  B &r = d = b;
  if (&r != &d)
    return 1;
  return d.i + d.j;
}
