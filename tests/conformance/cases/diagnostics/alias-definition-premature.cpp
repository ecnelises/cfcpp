/* cf-test
purpose = "Reject reference to the alias before its declaration is complete."
clauses = ["dcl.typedef", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.lookup.type"
*/
using A = struct {
  A *self; // cf-fail
};
int main() { return 42; }
