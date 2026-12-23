/* cf-test
purpose = "An evaluated parameter use in a default argument is ill-formed even if a global has the same name."
clauses = ["dcl.fct.default","basic.scope.param"]
mode = "diagnose"
code = "E.param.default"
*/
int index;
int f(int index, int step = index); // cf-fail
