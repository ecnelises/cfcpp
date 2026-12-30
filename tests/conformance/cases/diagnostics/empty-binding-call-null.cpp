/* cf-test
purpose = "Reject a reference argument through a null pointer even if unused."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int f(const int &) { return 42; }
static_assert(f(*static_cast<int *>(nullptr)) == 42); // cf-fail
int main() { return 0; }
