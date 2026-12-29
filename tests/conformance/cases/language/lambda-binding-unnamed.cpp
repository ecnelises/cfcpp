/* cf-test
purpose = "Keep a copied local in the presence of an unnamed parameter."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  auto f = [=](decltype(n)) { return n; };
  n = 9;
  return f(2);
}
