/* cf-test
purpose = "Pass a captureless closure to an ordinary bool parameter."
clauses = ["expr.prim.lambda.closure", "conv.bool"]
mode = "run"
result = 42
*/
int check(bool) { return 42; }
int main() {
  return check([]() {});
}
