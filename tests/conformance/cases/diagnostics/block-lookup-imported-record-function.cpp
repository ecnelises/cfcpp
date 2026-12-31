/* cf-test
purpose = "Preserve the typedef-name status of an imported class alias."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.block"
*/
namespace ns {
struct T {};
using A = T;
} // namespace ns
int main() {
  using ns::A;
  int A(int); // cf-fail
  return 42;
}
