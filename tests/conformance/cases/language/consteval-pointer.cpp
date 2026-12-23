/* cf-test
purpose = "Allow function pointer use inside an immediate function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval int call(int n) {
  auto p = &twice;
  return p(n);
}
int main() { return call(21); }
