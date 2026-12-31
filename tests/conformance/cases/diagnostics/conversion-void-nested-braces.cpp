/* cf-test
purpose = "Reject a nested empty list as a void initializer."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int effects;
void touch() { ++effects; }
int main() {
  void{{}}; // cf-fail
  return effects == 0 ? 42 : 1;
}
