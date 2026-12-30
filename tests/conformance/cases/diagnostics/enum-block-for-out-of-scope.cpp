/* cf-test
purpose = "End the visibility of a for initializer at the loop boundary."
clauses = ["stmt.pre", "stmt.for"]
mode = "diagnose"
code = "E.lookup.name"
*/
int main() {
  for (enum : short{A = 42} e = A;;) {
    break;
  }
  return A; // cf-fail
}
