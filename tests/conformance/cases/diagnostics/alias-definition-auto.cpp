/* cf-test
purpose = "Reject auto with no deduction context."
clauses = ["dcl.typedef", "dcl.spec.auto"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
using A = auto; // cf-fail
int main() { return 42; }
