/* cf-test
purpose = "Preserve an otherwise valid constant pointer with a cv change."
clauses = ["expr.reinterpret.cast", "expr.const", "expr.const.cast"]
mode = "run"
result = 42
*/
static const int x = 42;
constexpr auto p = (int *)&x;
int main() { return *p; }
