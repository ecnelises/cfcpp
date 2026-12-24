/* cf-test
purpose = "Shadow an init-capture in the lambda body."
clauses = ["basic.scope.scope", "expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  return [_ = 0] {
    int _ = 42;
    return _;
  }();
}
