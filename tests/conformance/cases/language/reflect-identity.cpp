/* cf-test
purpose = "A null reflection differs from the global namespace"
clauses = ["expr.reflect", "basic.fundamental", "expr.eq"]
mode = "run"
result = 42
years = [26]
*/
using I = decltype(^^::);
static_assert(^^int != ^^double);
static_assert(^^int == ^^int);
static_assert(I{} != ^^::);
int main() { return 42; }
