/* cf-test
purpose = "Ignore a discarded class prvalue when deducing an integer return."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "run"
result = 42
*/
struct X {};
auto f() {
  if constexpr (false) {
    return X{};
  }
  return 42;
}
int main() { return f(); }
