/* cf-test
purpose = "Reject default arguments in a function typedef."
clauses = ["dcl.typedef", "dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
typedef int F(int n = 1); // cf-fail
int main() { return 42; }
