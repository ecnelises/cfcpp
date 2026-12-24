/* cf-test
purpose = "A pointer to function cannot introduce default arguments in its pointed-to type."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
int (*p)(int n = 42); // cf-fail
