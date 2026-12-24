/* cf-test
purpose = "Function contract specifiers require C++26."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
int f() pre(true); // cf-fail
