/* cf-test
purpose = "Combine a captured parameter type and an invented template parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 40;
  auto f = [&](decltype(n) a, auto b) { return n + a + b; };
  return f(1, 1);
}
