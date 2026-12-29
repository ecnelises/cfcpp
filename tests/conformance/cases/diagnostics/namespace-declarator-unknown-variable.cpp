/* cf-test
purpose = "Reject an unknown namespace in an object definition."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int Missing::x = 42; // cf-fail

int main() { return 42; }
