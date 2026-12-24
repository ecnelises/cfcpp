/* cf-test
purpose = "Report a reference in the later declarator initializer."
clauses = ["basic.scope.scope", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int _ = 1;
  int _ = _ + 1; // cf-fail
}
