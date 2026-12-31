/* cf-test
purpose = "Check a local alias of an imported tag against a later object."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace ns {
struct S {};
} // namespace ns
int main() {
  using ns::S;
  using S = ns::S;
  int S = 0; // cf-fail
  return 42;
}
