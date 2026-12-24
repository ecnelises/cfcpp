/* cf-test
purpose = "An expansion by itself provides no break target"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
void f() {
  template for (int i : {1, 2}) {
    break; // cf-fail
  }
}
