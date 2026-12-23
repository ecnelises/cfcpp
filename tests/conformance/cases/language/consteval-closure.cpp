/* cf-test
purpose = "Escalate a closure call operator from an immediate invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int main() {
  auto f = [](int x) { return twice(x); };
  return f(21);
}
