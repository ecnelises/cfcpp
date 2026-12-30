/* cf-test
purpose = "Pass an argument through a dereferenced closure."
clauses = ["expr.prim.lambda.closure", "expr.unary.op"]
mode = "run"
result = 42
*/
int main() {
  auto f = [](int x) { return x; };
  return (*f)(42);
}
