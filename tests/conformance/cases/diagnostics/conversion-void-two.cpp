/* cf-test
purpose = "Require a single expression or empty parentheses in a conversion to void."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  void(1, 2); // cf-fail
  return 42;
}
