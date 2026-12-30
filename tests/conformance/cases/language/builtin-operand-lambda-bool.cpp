/* cf-test
purpose = "Initialize bool from a captureless closure."
clauses = ["expr.prim.lambda.closure", "conv.bool"]
mode = "run"
result = 42
*/
int main() {
  auto f = [] {};
  bool v = f;
  return v ? 42 : 0;
}
