/* cf-test
purpose = "Reject a void return value from an integer function."
clauses = ["expr.type.conv", "stmt.return"]
mode = "diagnose"
code = "E.type.conversion"
*/
int effects;
void touch() { ++effects; }
int main() {
  return void(); // cf-fail
  return effects == 0 ? 42 : 1;
}
