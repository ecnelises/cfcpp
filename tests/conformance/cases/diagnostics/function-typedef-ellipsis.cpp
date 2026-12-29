/* cf-test
purpose = "Reject a variadic function where a fixed signature is required."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.conversion"
*/
typedef int F(int);
int f(int, ...);
F *p = f; // cf-fail
int main() { return 42; }
