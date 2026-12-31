/* cf-test
purpose = "Recover an imported enum hidden by a function."
clauses = ["namespace.udecl", "basic.lookup.elab"]
mode = "run"
result = 42
*/
namespace ns {
enum E { ok };
}
int main() {
  using ns::E;
  int E(int);
  enum E *p;
  return 42;
}
