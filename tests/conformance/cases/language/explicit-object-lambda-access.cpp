/* cf-test
purpose = "Read a by-copy capture through a forwarded closure"
clauses = ["dcl.fct","expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [23,26]
*/
int main() {
  int x = 40;
  auto f = [x](this auto &&self, int n) { return x + n; };
  return f(2);
}
