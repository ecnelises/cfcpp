/* cf-test
purpose = "A derived class hides implicit base assignments without a using-declaration."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.type.conversion"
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
  d = b; // cf-fail
  return d.i + d.j;
}
