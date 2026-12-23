/* cf-test
purpose = "Run a void immediate invocation before emitting runtime code."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval void check(int n) {
  if (n == 0)
    throw n;
}
int main() {
  check(1);
  return 42;
}
