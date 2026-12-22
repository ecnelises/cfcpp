/* cf-test
purpose = "Taking and comparing an ordinary function address does not evaluate its body."
clauses = ["expr.const","expr.unary.op"]
mode = "run"
result = 42
*/
int runtime(int v) { return v + 1; }
constexpr auto fn = &runtime;
static_assert(fn == &runtime);
int main() { return fn(41); }
