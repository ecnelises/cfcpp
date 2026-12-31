/* cf-test
purpose = "Reject an elaborated enum type referring through an alias."
clauses = ["basic.lookup.elab", "dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace ns {
enum Q { q };
}
int main() {
  using S = ns::Q;
  enum S *p; // cf-fail
  return 42;
}
