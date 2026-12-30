/* cf-test
purpose = "Reject a floating underlying type."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
int main() {
  enum : float { A = 42 }; // cf-fail
  return A;
}
