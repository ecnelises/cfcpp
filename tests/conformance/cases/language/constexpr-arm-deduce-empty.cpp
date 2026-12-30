/* cf-test
purpose = "Do not infer void from a discarded empty return."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  if constexpr (false) {
    return;
  }
  return 42;
}
int main() { return f(); }
