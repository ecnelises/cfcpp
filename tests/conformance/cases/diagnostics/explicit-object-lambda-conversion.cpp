/* cf-test
purpose = "Reject function pointer conversion of an explicit object lambda"
clauses = ["dcl.fct","expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.lambda.convert"
years = [23,26]
*/
int (*p)(int) = [](this int n) { return n; }; // cf-fail
