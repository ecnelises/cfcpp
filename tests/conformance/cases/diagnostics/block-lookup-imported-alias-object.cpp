/* cf-test
purpose = "Reject an object named by an imported scalar alias."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace data {
using F = int;
}
int main() {
  using data::F;
  int F = 42; // cf-fail
  return 42;
}
