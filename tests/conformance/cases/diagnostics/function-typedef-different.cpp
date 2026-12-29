/* cf-test
purpose = "Reject a new parameter type in a repeated typedef."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.sema"
*/
typedef int F(int);
typedef int F(long); // cf-fail
int main() { return 42; }
