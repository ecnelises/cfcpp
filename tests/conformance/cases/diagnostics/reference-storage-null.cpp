/* cf-test
purpose = "Reject a constant reference initialized from a null pointer."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr const int &r = *static_cast<int *>(nullptr); // cf-fail
int main() { return 0; }
