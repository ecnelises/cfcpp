/* cf-test
purpose = "Reject a missing globally qualified enum."
clauses = ["dcl.type.elab", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.type"
*/
enum ::Missing e; // cf-fail
int main() { return 42; }
