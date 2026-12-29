/* cf-test
purpose = "Reject a named void parameter."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
void f(void a); // cf-fail
int main() { return 42; }
