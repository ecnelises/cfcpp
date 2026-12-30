/* cf-test
purpose = "Test two captureless closures as conditions."
clauses = ["expr.prim.lambda.closure", "expr.log.and"]
mode = "run"
result = 42
*/
int main() {
  auto f = [] {};
  return f && f ? 42 : 0;
}
