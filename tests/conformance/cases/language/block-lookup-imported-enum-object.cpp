/* cf-test
purpose = "Allow an imported enum tag and object to share a name."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace ns {
enum E { ok };
}
int main() {
  using ns::E;
  int E = 0;
  return 42;
}
