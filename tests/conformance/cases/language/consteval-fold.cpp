/* cf-test
purpose = "Fold a constant immediate invocation in an ordinary constexpr function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
constexpr int add(int x) { return x + twice(20); }
int main() {
  int x = 2;
  return add(x);
}
