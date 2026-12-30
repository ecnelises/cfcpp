/* cf-test
purpose = "Check narrowing in a discarded statement outside a template."
clauses = ["expr.cast", "stmt.if"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int main() {
  if constexpr (false) {
    int *p = nullptr;
    return int(p); // cf-fail
  }
  return 42;
}
