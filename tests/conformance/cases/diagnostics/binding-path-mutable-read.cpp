/* cf-test
purpose = "Reject a constant-expression read of a mutable materialized object through a constant reference."
clauses = ["dcl.constinit", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct D {
  int x, y;
};
constexpr const int &r = true ? D{42, 2}.x : D{3, 4}.y;
static_assert(r == 42); // cf-fail
int main() { return r; }
