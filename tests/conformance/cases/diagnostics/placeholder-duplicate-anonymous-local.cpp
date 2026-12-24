/* cf-test
purpose = "Keep injected local union members distinct from placeholders."
clauses = ["basic.scope.scope", "class.union.anon"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int main() {
  int _ = 1;
  union {
    int _; // cf-fail
  };
}
