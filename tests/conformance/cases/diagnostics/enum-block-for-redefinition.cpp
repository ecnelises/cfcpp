/* cf-test
purpose = "Reject redeclaring the initializer in the outermost loop body."
clauses = ["stmt.pre", "stmt.for"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
int main() {
  for (enum : int{A = 42} e = A;;) {
    int e = 0; // cf-fail
  }
  return 1;
}
