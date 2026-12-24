/* cf-test
purpose = "Distinguish a function type and a function"
clauses = ["expr.reflect", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
constexpr int f(int) { return 42; }
static_assert(^^int(int) == ^^int(int));
int main() { return [:^^f:](1); }
