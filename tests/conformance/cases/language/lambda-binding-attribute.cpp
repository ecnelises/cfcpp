/* cf-test
purpose = "Use the actual parameter after its leading attribute."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 40;
  auto f = [=]([[maybe_unused]] decltype(n) x) { return n + x; };
  return f(2);
}
