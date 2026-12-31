/* cf-test
purpose = "Reject a global definition inside a nested namespace."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int i = 42;
void g();
namespace N {
void ::g() { return; } // cf-fail
} // namespace N
int main() {
  g();
  return 42;
}
