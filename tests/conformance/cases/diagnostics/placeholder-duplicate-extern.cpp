/* cf-test
purpose = "Reject a later extern declaration."
clauses = ["basic.scope.scope", "dcl.stc"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int main() {
  int _ = 1;
  extern int _; // cf-fail
}
