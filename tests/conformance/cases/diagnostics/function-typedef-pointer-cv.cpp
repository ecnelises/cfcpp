/* cf-test
purpose = "Reject pointers to cv-qualified functions."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
typedef int F(int) const;

F *p; // cf-fail
int main() { return 42; }
