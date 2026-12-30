/* cf-test
purpose = "Reject decltype(auto) as the aliased type."
clauses = ["dcl.typedef", "dcl.spec.auto"]
mode = "diagnose"
code = "E.alias.placeholder"
*/
using A = decltype(auto); // cf-fail
int main() { return 42; }
