/* cf-test
purpose = "Diagnose an undeclared name in a discarded return."
clauses = ["stmt.if", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    return missing; // cf-fail
  }
  return v;
}
