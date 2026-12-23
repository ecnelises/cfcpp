/* cf-test
purpose = "Invoke a lambda with an explicitly immediate call operator."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int main() {
  auto f = [](int x) consteval { return twice(x); };
  return f(21);
}
