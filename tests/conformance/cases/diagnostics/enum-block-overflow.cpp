/* cf-test
purpose = "Reject a value outside the underlying unsigned byte range."
clauses = ["stmt.label", "dcl.enum"]
mode = "diagnose"
code = "E.enum.range"
*/
int main() {
  enum : unsigned char { A = 256 }; // cf-fail
  return 42;
}
