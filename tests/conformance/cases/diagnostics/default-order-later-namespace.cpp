/* cf-test
purpose = "Report the missing default on the redeclaration that starts the default list."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
int call(int, int);
int call(int = 1, int); // cf-fail
