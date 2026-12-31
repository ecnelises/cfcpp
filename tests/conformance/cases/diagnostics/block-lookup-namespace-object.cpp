/* cf-test
purpose = "Reject a conflicting object after a namespace alias."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  namespace F = lib;
  int F = 42; // cf-fail
  return 42;
}
