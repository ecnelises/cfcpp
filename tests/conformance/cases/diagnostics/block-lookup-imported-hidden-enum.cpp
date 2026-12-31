/* cf-test
purpose = "Ordinary lookup must see the object that hides an imported enum."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace ns {
enum E { ok };
}
int main() {
  using ns::E;
  int E = 0;
  E *p; // cf-fail
  return 42;
}
