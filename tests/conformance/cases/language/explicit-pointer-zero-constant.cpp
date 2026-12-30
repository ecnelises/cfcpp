/* cf-test
purpose = "Permit a null pointer conversion in a constant expression."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "run"
result = 42
*/
constexpr auto a = (int *)0;
int main() { return a ? 1 : 42; }
