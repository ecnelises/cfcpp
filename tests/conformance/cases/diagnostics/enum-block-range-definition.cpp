/* cf-test
purpose = "Reject a type definition in the range declaration itself."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "diagnose"
code = "E.type.elaborated"
*/
int main() {
  int a[1]{};
  for (enum : unsigned{A = 42} v : a) { // cf-fail
  }
  return 42;
}
