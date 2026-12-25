/* cf-test
purpose = "Diagnose a case label inside an empty template for expansion that targets an outer switch"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.expansion.label"
years = [26]
*/
int f(int n) {
  switch (n) {
    template for (auto x : {}) {
    case 1: // cf-fail
      return 1;
    }
  default:
    return 0;
  }
}
