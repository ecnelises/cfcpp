/* cf-test
purpose = "A scalar has no structured binding size"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.binding"
years = [26]
*/
void f() {
  template for (auto x : 0) {} // cf-fail
}
