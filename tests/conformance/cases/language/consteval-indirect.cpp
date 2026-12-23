/* cf-test
purpose = "Supply an immediate result to an ordinary function pointer call."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int answer(int k) { return k; }
int main() {
  auto f = &answer;
  return f(twice(21));
}
