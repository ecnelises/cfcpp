/* cf-test
purpose = "Reject a reference argument that designates an array end even if unused."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int f(const int &) { return 42; }
constexpr int a[2]{};
static_assert(f(a[2]) == 42); // cf-fail
int main() { return 0; }
