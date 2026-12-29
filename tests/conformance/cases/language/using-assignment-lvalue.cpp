/* cf-test
purpose = "Copy the base subobject and leave the derived member untouched."
clauses = ["namespace.udecl", "class.copy.assign"]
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
  d = b;
  return d.i + d.j;
}
