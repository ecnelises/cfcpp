/* cf-test
purpose = "Reject a reference to a hypothetical empty array element."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
constexpr E empty[2]{};
constexpr auto &bad = empty[2]; // cf-fail
int main() { return 0; }
