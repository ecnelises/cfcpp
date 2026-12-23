/* cf-test
purpose = "Evaluate an immediate invocation in a discarded-value expression."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval int f() { return 5; }
int main() { return (f(), twice(21)); }
