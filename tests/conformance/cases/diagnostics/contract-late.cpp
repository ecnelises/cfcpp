/* cf-test
purpose = "A later declaration cannot add contract specifiers."
clauses = ["dcl.contract.func"]
mode = "diagnose"
code = "E.contract.redeclaration"
years = [26]
*/
int f(int);
int f(int n) pre(n > 0) { return n; } // cf-fail
