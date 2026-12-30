/* cf-test
purpose = "Preserve a function reference across a constant call."
clauses = ["expr.const", "dcl.ref"]
mode = "run"
result = 42
*/
constexpr int f() { return 42; }
using Fn = int();
constexpr Fn &pass(Fn &fn) { return fn; }
static_assert(pass(f)() == 42);
int main() { return pass(f)(); }
