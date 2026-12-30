/* cf-test
purpose = "Check names in a nested unselected statement outside templates."
clauses = ["stmt.if", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    if constexpr (false)
      z(); // cf-fail
  }
  return v;
}
