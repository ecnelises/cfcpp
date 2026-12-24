/* cf-test
purpose = "Reject a runtime automatic reflection"
clauses = ["expr.const.reflect"]
mode = "diagnose"
code = "E.reflect.runtime"
years = [26]
*/
int main() {
  auto x = ^^int; // cf-fail
}
