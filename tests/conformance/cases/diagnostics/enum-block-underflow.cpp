/* cf-test
purpose = "Reject a negative enumerator with a fixed unsigned base."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.enum.range"
*/
int main() {
  enum : unsigned { A = -1 }; // cf-fail
  return 42;
}
