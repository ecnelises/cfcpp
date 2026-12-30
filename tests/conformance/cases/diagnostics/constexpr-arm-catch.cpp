/* cf-test
purpose = "Check a discarded exception handler."
clauses = ["stmt.if", "except.handle"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  if constexpr (false)
    try {
      throw 3;
    } catch (...) {
      return bad; // cf-fail
    }
  return 42;
}
