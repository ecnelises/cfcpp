/* cf-test
purpose = "Check a reference initializer even through a reference-preserving cast."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int a[] = {1, 2};
constexpr auto &r = static_cast<const int &>(*(a + 2)); // cf-fail
int main() { return 0; }
