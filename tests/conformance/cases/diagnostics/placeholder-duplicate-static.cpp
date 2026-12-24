/* cf-test
purpose = "Reject a later static placeholder."
clauses = ["basic.scope.scope", "dcl.stc"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
int main() {
  int _ = 1;
  static int _ = 2; // cf-fail
}
