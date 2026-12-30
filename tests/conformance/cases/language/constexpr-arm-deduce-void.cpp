/* cf-test
purpose = "Ignore a discarded void expression during deduction."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  if constexpr (false) {
    return void();
  }
  return 42;
}
int main() { return f(); }
