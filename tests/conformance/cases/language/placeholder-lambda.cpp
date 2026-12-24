/* cf-test
purpose = "Copy a unique placeholder before a second is declared."
clauses = ["basic.scope.scope", "expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int _ = 42;
  auto f = [_] { return _; };
  int _ = 1;
  return f();
}
