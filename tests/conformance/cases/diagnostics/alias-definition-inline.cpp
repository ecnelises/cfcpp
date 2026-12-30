/* cf-test
purpose = "Reject inline as a type specifier."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.alias.specifier"
*/
using X = inline int; // cf-fail
int main() { return 42; }
