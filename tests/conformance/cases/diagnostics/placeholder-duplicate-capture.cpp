/* cf-test
purpose = "Keep the single appearance rule in a lambda capture list."
clauses = ["basic.scope.scope", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
years = [26]
*/
int main() {
  return [_ = 1, _ = 2] { return 42; }(); // cf-fail
}
