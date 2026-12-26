/* cf-test
purpose = "A closure defined in the initializer of an internal variable is TU-local."
clauses = ["basic.link", "module.interface", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_lambda_type;
static auto internal = [] { return 0; };
export int call(decltype(internal) value); // cf-fail
