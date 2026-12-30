/* cf-test
purpose = "Reject a reference result immediately past an empty base."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
struct D : E {
  int x;
};
constexpr D d{{}, 42};
constexpr const E &past(const E &e) { return *(&e + 1); } // cf-fail
constexpr const E &r = past(d);
int main() { return 0; }
