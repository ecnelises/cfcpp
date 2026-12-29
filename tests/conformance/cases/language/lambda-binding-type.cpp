/* cf-test
purpose = "Reference the same local in a parameter type and the lambda body."
clauses = ["expr.prim.lambda.capture", "dcl.type.decltype"]
mode = "run"
result = 42
*/
int main() {
  int n = 40;
  auto f = [&](decltype(n) x) { return n + x; };
  return f(2);
}
