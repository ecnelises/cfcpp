/* cf-test
purpose = "Reject friend in a defining-type-id."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.alias.specifier"
*/
using X = friend int; // cf-fail
int main() { return 42; }
