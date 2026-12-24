/* cf-test
purpose = "Reject a simple capture of an ambiguous name."
clauses = ["basic.scope.scope", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  int _ = 1;
  int _ = 2;
  return [_] { return _; }(); // cf-fail
}
