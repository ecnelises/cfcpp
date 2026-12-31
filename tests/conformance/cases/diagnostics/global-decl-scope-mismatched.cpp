/* cf-test
purpose = "Reject a definition with a different parameter list."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int i = 42;
int g(int);
int ::g() { return 42; } // cf-fail
int main() { return g(); }
