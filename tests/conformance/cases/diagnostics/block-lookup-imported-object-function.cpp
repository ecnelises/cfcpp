/* cf-test
purpose = "Check a block function against an imported object."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.block"
*/
namespace ns {
int object = 42;
}
int main() {
  using ns::object;
  int object(int); // cf-fail
  return 42;
}
