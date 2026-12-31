/* cf-test
purpose = "Reject an elaborated class name naming an imported alias."
clauses = ["namespace.udecl", "basic.lookup.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace ns {
struct T {};
using A = T;
} // namespace ns
int main() {
  using ns::A;
  struct A *p; // cf-fail
  return 42;
}
