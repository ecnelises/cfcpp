/* cf-test
purpose = "A reflection has no integral conversion"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.type.conversion"
years = [26]
*/
int main() {
  return int(^^int); // cf-fail
}
