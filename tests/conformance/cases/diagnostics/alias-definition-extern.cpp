/* cf-test
purpose = "Reject extern as a type specifier."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.alias.specifier"
*/
using X = extern int; // cf-fail
int main() { return 42; }
