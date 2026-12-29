/* cf-test
purpose = "Reject a return type mismatch in pointer initialization."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.conversion"
*/
typedef int F(int);
long f(int);
F *p = f; // cf-fail
int main() { return 42; }
