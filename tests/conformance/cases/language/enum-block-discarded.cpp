/* cf-test
purpose = "Check an enum definition inside a discarded statement."
clauses = ["stmt.label", "stmt.if"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (false) {
    enum : int { A = 42 };
  }
  return 42;
}
