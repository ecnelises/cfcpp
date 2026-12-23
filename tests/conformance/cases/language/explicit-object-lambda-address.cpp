/* cf-test
purpose = "Take a captureless call operator address with an unrelated parameter type"
clauses = ["dcl.fct","expr.prim.lambda.closure","expr.unary.op"]
mode = "run"
result = 42
years = [23,26]
*/
struct W {
  int x;
};
int main() {
  auto f = [](this W w) { return w.x; };
  auto p = &decltype(f)::operator();
  return p(W{42});
}
