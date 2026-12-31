/* cf-test
purpose = "Reject a new function declared with an explicit global qualifier."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int i = 42;
int ::g() { return 42; } // cf-fail
int main() { return g(); }
