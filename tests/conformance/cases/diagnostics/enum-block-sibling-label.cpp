/* cf-test
purpose = "Reject duplicate label definitions in sibling blocks."
clauses = ["stmt.label"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  {
  same:;
  }
  {
  same:; // cf-fail
  }
  return 0;
}
