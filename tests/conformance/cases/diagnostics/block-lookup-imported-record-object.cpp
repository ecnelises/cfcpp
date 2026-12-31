/* cf-test
purpose = "Reject a local object colliding with an imported class alias."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace ns {
struct T {};
using A = T;
} // namespace ns
int main() {
  using ns::A;
  int A = 0; // cf-fail
  return 42;
}
