/* cf-test
purpose = "Keep a use distinct from an occurrence in a parameter array bound."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int main() {
  int n = 40;
  auto f = [&](int x[sizeof(n)]) { return n + x[0]; };
  int a[sizeof(n)]{2};
  return f(a);
}
