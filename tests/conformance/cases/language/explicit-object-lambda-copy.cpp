/* cf-test
purpose = "Isolate two invocations by copying the closure"
clauses = ["dcl.fct","expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
  int x = 40;
  auto f = [x](this auto self, int n) {
    x += n;
    return x;
  };
  return f(1) + f(1) - 40;
}
