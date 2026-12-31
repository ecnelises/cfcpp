/* cf-test
purpose = "Check a function name against a local namespace alias."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.decl.block"
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  namespace F = lib;
  int F(int); // cf-fail
  return 42;
}
