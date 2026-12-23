/* cf-test
purpose = "Return an ordinary runtime function pointer from an immediate function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int value() { return 42; }
consteval auto get() { return value; }
int main() {
  auto f = get();
  return f();
}
