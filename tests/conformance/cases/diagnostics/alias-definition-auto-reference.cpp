/* cf-test
purpose = "Reject a reference to an unresolved placeholder."
clauses = ["dcl.typedef", "dcl.spec.auto"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
using A = auto &; // cf-fail
int main() { return 42; }
