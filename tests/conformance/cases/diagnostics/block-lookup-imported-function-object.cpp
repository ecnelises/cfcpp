/* cf-test
purpose = "Check a local variable against an imported function."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace ns {
int f() { return 42; }
} // namespace ns
int main() {
  using ns::f;
  int f = 0; // cf-fail
  return 42;
}
