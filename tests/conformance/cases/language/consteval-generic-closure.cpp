/* cf-test
purpose = "Escalate a generic closure specialization that depends on its parameter."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int main() {
  auto f = [](auto x) { return twice(x); };
  return f(21);
}
