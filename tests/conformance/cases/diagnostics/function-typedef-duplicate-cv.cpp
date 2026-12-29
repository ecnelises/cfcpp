/* cf-test
purpose = "Reject a repeated qualifier in the function declarator."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.class.cv"
*/
typedef int Op(int) const const; // cf-fail
int main() { return 42; }
