/* cf-test
purpose = "Reject auto as the destination of a C-style cast."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.conversion"
years = [23, 26]
*/
int main() {
  int i = 42;
  return (auto)i; // cf-fail
}
