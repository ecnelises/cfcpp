/* cf-test
purpose = "Distinguish a nested prototype name from the parameter of the closure."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int incr(int x) noexcept { return x; }
int main() {
  int n = 40;
  auto f = [&](int (*fn)(int n)) { return n + fn(2); };
  return f(incr);
}
