/* cf-test
purpose = "Preserve a multi-level qualification conversion in a constant expression."
clauses = ["expr.reinterpret.cast", "conv.qual", "expr.const"]
mode = "run"
result = 42
*/
int x = 42;
constexpr const int *p = &x;
constexpr const int *const *a = (const int *const *)&p;
int main() { return **a; }
