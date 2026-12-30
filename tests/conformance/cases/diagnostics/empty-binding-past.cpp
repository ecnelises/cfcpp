/* cf-test
purpose = "Reject a reference past an empty base even when the derived object has more bytes."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E *p = static_cast<const E *>(&d) + 1;
constexpr const E &e = *p; // cf-fail
int main() { return 0; }
