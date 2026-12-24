/* cf-test
purpose = "Reject a reference after two placeholders."
clauses = ["basic.scope.scope", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int _ = 1;
  long _ = 2;
  return _; // cf-fail
}
