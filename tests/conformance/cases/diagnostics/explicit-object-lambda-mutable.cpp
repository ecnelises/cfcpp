/* cf-test
purpose = "Exclude mutable from explicit object lambda specifiers"
clauses = ["dcl.fct","expr.prim.lambda.general"]
mode = "diagnose"
code = "E.object.lambda"
years = [23,26]
*/
auto f = [](this auto &s) mutable {}; // cf-fail
