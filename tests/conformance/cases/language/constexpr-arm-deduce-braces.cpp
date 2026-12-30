/* cf-test
purpose = "Exclude a discarded braced return from deduction."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  if constexpr (false) {
    return {1, 2};
  }
  return 42;
}
int main() { return f(); }
