/* cf-test
purpose = "Reject mutable in a defining-type-id."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.decl.mutable"
*/
using X = mutable int; // cf-fail
int main() { return 42; }
