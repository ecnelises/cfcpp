/* cf-test
purpose = "The constant address of a namespace-scope reference designates its referent"
clauses = ["expr.unary.op","dcl.init.ref","expr.const"]
mode = "run"
result = 42
*/
constexpr int n = 42;
constexpr const int &ref = n;
constexpr auto *p = &ref;
static_assert(p == &n);
int main() { return *p; }
