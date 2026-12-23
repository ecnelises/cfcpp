/* cf-test
purpose = "Defer calls within the body of an immediate function."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval int plus(int n) { return twice(n) + 2; }
int main() { return plus(20); }
