/* cf-test
purpose = "Reject class definitions in an ordinary sizeof type-id."
clauses = ["dcl.typedef", "expr.sizeof"]
mode = "diagnose"
code = "E.parse"
*/
int main() {
  return sizeof(struct B { int x; }); // cf-fail
}
