/* cf-test
purpose = "Modify a reference capture through the closure"
clauses = ["dcl.fct","expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
  int x = 40;
  auto f = [&](this auto &&self, int n) { x += n; };
  f(2);
  return x;
}
