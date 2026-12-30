/* cf-test
purpose = "Preserve the constant conversion to void pointer."
clauses = ["expr.reinterpret.cast", "expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
int x = 42;
constexpr auto p = (void *)&x;
int main() { return 42; }
