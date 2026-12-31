/* cf-test
purpose = "Check an imported alias against an earlier block function."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace data {
using F = int;
}
int main() {
  int F(int);
  using data::F; // cf-fail
  return 42;
}
