/* cf-test
purpose = "Check a local class definition even when no instance is created."
clauses = ["stmt.if", "class.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    struct X {
      int f() { return bad; } // cf-fail
    };
  }
  return v;
}
