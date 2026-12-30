/* cf-test
purpose = "Keep a valid function reference through an explicit indirection."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int f() { return 42; }
constexpr auto &fn = *(&f);
static_assert(fn() == 42);
int main() { return fn(); }
