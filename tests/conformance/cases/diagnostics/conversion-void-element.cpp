/* cf-test
purpose = "Reject a nonempty braced initializer for void."
clauses = ["expr.type.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  void{1}; // cf-fail
  return 42;
}
