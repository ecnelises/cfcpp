/* cf-test
purpose = "Retain an identity conversion of a pointer in a constant expression."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "run"
result = 42
*/
int x = 42;
constexpr auto p = (int *)&x;
int main() { return *p; }
