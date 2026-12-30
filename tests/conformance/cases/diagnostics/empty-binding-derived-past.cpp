/* cf-test
purpose = "Require a derived object before converting a reference to its empty base."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
struct D : E {
  int x;
};
constexpr D a[1] = {};
constexpr const E &e = a[1]; // cf-fail
int main() { return 0; }
