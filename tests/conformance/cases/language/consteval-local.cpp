/* cf-test
purpose = "Use a local constexpr object in an immediate invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int main() {
  constexpr int x = 21;
  return twice(x);
}
