/* cf-test
purpose = "Reject a second definition of the same label even without a jump."
clauses = ["stmt.label"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
start:
  return 1;
start: // cf-fail
  return 2;
}
