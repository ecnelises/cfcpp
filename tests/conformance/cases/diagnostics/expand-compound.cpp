/* cf-test
purpose = "Require a compound body"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.expansion.body"
years = [26]
*/
void f() {
  template for (int n : {1, 2}) return; // cf-fail
}
