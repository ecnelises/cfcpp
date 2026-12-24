/* cf-test
purpose = "Reject a static range declaration"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.expansion.declaration"
years = [26]
*/
void f() {
  template for (static auto n : {1, 2}) {} // cf-fail
}
