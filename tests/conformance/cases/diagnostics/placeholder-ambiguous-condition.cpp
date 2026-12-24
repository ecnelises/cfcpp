/* cf-test
purpose = "Reject access to the repeated placeholder in an if header."
clauses = ["basic.scope.scope", "stmt.if"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  if (int _ = 1; int _ = 2)
    return _; // cf-fail
}
