/* cf-test
purpose = "Check a local namespace alias against a function name."
clauses = ["basic.scope.block"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
namespace lib {
struct F {};
} // namespace lib
int main() {
  int F(int);
  namespace F = lib; // cf-fail
  return 42;
}
