/* cf-test
purpose = "Reject a block function using an imported alias name."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.block"
*/
namespace data {
using F = int;
}
int main() {
  using data::F;
  int F(int); // cf-fail
  return 42;
}
