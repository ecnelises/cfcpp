/* cf-test
purpose = "Recover an imported class hidden by a function."
clauses = ["namespace.udecl", "basic.lookup.elab"]
mode = "run"
result = 42
*/
namespace ns {
struct S {};
} // namespace ns
int main() {
  using ns::S;
  int S(int);
  struct S *p;
  return 42;
}
