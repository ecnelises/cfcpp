/* cf-test
purpose = "Reject binding to an empty class through a null pointer."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
constexpr auto &bad = *static_cast<E *>(nullptr); // cf-fail
int main() { return 0; }
