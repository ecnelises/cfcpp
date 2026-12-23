/* cf-test
purpose = "Require a deleted definition to be the initial declaration"
clauses = ["dcl.fct.def.delete"]
mode = "diagnose"
code = "E.delete.redeclaration"
*/
int f(int);
int f(int) = delete; // cf-fail
