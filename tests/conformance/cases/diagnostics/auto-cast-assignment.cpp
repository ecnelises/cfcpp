/* cf-test
purpose = "Reject assignment to a scalar prvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.type.modify"
years = [23, 26]
*/
int main() {
  int i = 1;
  auto(++i) = 42; // cf-fail
  return i;
}
