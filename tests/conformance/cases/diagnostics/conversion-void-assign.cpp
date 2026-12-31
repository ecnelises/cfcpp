/* cf-test
purpose = "Reject a void initializer for an integer."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int n = void(); // cf-fail
  return 42;
}
