/* cf-test
purpose = "Check lookup in the unselected else after an if initializer."
clauses = ["stmt.if", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  if constexpr (int n = 42; true)
    return n;
  else
    return notfound; // cf-fail
}
