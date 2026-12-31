/* cf-test
purpose = "Reject braces as the single parenthesized argument to a void cast."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int effects;
void touch() { ++effects; }
int main() {
  void({}); // cf-fail
  return effects == 0 ? 42 : 1;
}
