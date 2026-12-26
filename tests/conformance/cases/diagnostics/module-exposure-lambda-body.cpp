/* cf-test
purpose = "Check references in a returned closure before the first call."
clauses = ["basic.link", "module.interface", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_lambda_body;
static int hidden() { return 0; }
export inline auto get() { // cf-fail
  return [] { return hidden(); };
}
