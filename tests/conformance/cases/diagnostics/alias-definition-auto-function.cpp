/* cf-test
purpose = "Reject an unresolved function return placeholder."
clauses = ["dcl.typedef", "dcl.spec.auto"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
using F = auto(int); // cf-fail
int main() { return 42; }
