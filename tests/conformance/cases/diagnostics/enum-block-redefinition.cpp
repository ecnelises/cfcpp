/* cf-test
purpose = "Keep the enclosing scope of unscoped enumerators."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  enum : unsigned { A = 2 };
  enum : unsigned { A = 3 }; // cf-fail
  return 42;
}
