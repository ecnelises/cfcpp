/* cf-test
purpose = "Reject an ordinary loop header"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.expansion.declaration"
years = [26]
*/
void f() {
  template for (;;) {} // cf-fail
}
