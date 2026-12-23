/* cf-test
purpose = "Use an immediate boolean result as the condition of a conditional expression."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
consteval bool valid(int n) { return n == 21; }
int main() { return valid(21) ? 42 : 1; }
