/* cf-test
purpose = "Reject a duplicate enumerator name in the same list."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  enum : unsigned { A = 2, A = 40 }; // cf-fail
  return 42;
}
