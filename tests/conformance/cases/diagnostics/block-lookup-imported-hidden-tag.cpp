/* cf-test
purpose = "Ordinary lookup must see the object that hides an imported tag."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace ns {
struct S {};
} // namespace ns
int main() {
  using ns::S;
  int S = 0;
  S *p; // cf-fail
  return 42;
}
