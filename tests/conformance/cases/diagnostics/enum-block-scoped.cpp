/* cf-test
purpose = "Require a name for scoped enumerations."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.enum.name"
*/
int main() {
  enum class : int { A = 42 }; // cf-fail
  return A;
}
