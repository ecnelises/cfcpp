/* cf-test
purpose = "Diagnose an unqualified call with no declaration."
clauses = ["stmt.if", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    g(); // cf-fail
  }
  return v;
}
