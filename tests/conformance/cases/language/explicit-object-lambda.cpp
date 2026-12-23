/* cf-test
purpose = "Recurse by passing the closure by value"
clauses = ["dcl.fct","expr.prim.lambda.closure"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
  auto f = [](this auto self, int n) -> int {
    return n == 0 ? 0 : 2 + self(n - 1);
  };
  return f(21);
}
