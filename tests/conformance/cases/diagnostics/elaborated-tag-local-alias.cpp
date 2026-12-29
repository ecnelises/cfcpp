/* cf-test
purpose = "Reject a local alias for a class of the same name in another scope."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {};
} // namespace N
int main() {
  using S = N::S;
  struct S *p = nullptr; // cf-fail
  return 42;
}
