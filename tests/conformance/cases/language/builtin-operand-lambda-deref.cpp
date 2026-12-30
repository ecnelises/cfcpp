/* cf-test
purpose = "Call the function obtained by dereferencing a closure."
clauses = ["expr.prim.lambda.closure", "expr.unary.op"]
mode = "run"
result = 42
*/
int main() {
  auto f = []() { return 42; };
  return (*f)();
}
