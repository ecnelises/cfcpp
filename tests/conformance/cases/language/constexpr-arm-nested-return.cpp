/* cf-test
purpose = "An inner selected return cannot escape its discarded enclosing statement."
clauses = ["stmt.if", "stmt.return"]
mode = "run"
result = 42
*/
int main() {
  int v = 42;
  if constexpr (false) {
    if constexpr (true)
      return 0;
  }
  return v;
}
