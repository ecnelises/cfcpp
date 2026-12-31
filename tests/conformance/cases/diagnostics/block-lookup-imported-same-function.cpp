/* cf-test
purpose = "Recognize a local typedef-name introduced after importing its tag."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.decl.block"
*/
namespace ns {
struct S {};
} // namespace ns
int main() {
  using ns::S;
  using S = ns::S;
  int S(int); // cf-fail
  return 42;
}
