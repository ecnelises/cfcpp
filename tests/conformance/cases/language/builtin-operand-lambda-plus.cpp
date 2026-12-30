/* cf-test
purpose = "Keep the function pointer conversion under unary plus."
clauses = ["expr.prim.lambda.closure", "expr.unary.op"]
mode = "run"
result = 42
*/
int main() {
  auto f = [](int x) { return x; };
  return (+f)(42);
}
