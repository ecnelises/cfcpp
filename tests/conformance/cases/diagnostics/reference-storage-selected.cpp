/* cf-test
purpose = "Check the result of a glvalue conditional when binding a reference."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int a[] = {1, 42};
constexpr const auto &r = false ? a[0] : a[2]; // cf-fail
int main() { return 0; }
