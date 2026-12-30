/* cf-test
purpose = "Keep the original array bounds across parameter and result references."
clauses = ["expr.const", "dcl.ref"]
mode = "run"
result = 42
*/
constexpr const int &pass(const int &e) { return e; }
constexpr int a[]{7, 42};
static_assert((&pass(a[0]))[1] == 42);
int main() { return (&pass(a[0]))[1]; }
