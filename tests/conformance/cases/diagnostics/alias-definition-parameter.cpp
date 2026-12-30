/* cf-test
purpose = "Reject class definitions in a parameter type."
clauses = ["dcl.typedef", "dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
void f(struct A { int x; } a) {} // cf-fail
int main() { return 42; }
