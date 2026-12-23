/* cf-test
purpose = "Keep a stable binding for repeated uses of one unknown reference."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
constexpr bool same(int &a, int &b) { return &a == &b; }
void f(int &v) { static_assert(same(v, v)); }
int main() { return 42; }
