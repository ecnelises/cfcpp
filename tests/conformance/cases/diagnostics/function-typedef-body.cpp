/* cf-test
purpose = "Reject a body following a name declared using a function typedef."
clauses = ["dcl.fct", "dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int Op(int);

Op f { return 42; } // cf-fail
int main() { return 42; }
