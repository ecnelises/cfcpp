/* cf-test
purpose = "Require a prior global declaration for a qualified object."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int ::n = 42; // cf-fail
int main() { return n; }
