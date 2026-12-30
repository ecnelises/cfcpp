/* cf-test
purpose = "A discarded local declaration cannot enter a sibling branch."
clauses = ["stmt.if", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  if constexpr (false) {
    int a = 42;
  } else if constexpr (false) {
    a = 1; // cf-fail
  }
  return 42;
}
