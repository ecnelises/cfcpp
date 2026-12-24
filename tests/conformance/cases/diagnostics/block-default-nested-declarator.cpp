/* cf-test
purpose = "Nested parameters of function type cannot have default arguments."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
int f(int g(int n = 42)); // cf-fail
