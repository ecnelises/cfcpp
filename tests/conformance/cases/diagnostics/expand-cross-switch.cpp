/* cf-test
purpose = "Prevent case labels from naming an enclosing switch"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.expansion.label"
years = [26]
*/
void f(int n) {
  switch (n) {
    template for (int x : {1, 2}) {
    case 1: // cf-fail
      return;
    }
  }
}
