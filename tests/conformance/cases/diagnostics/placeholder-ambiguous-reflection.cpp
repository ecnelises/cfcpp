/* cf-test
purpose = "Resolve reflected variable names by ordinary lookup."
clauses = ["basic.scope.scope", "expr.reflect"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int _ = 1;
  int _ = 2;
  constexpr auto name = ^^_; // cf-fail
}
