/* cf-test
purpose = "Reject a named object declarator on the right of an alias."
clauses = ["dcl.typedef", "dcl.name"]
mode = "diagnose"
code = "E.parse"
*/
using A = union {
  int x;
} v; // cf-fail
int main() { return 42; }
