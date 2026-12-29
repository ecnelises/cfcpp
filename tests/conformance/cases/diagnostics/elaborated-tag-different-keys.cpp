/* cf-test
purpose = "Check the key even when both declarations are incomplete."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct S;
union S; // cf-fail
int main() { return 42; }
