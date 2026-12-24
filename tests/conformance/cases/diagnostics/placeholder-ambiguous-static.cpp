/* cf-test
purpose = "Reject access after an automatic variable follows a static."
clauses = ["basic.scope.scope", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  static int _ = 1;
  int _ = 2;
  return _; // cf-fail
}
