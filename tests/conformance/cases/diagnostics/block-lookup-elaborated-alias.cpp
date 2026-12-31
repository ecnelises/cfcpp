/* cf-test
purpose = "Reject an elaborated class type referring through an alias."
clauses = ["basic.lookup.elab", "dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace ns {
struct T {};
} // namespace ns
int main() {
  using S = ns::T;
  struct S *p; // cf-fail
  return 42;
}
