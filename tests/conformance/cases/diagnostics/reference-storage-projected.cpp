/* cf-test
purpose = "Reject a past-the-end subscript projected from a materialized object."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct D {
  int a[2];
};
struct R {
  const int &x;
};
constexpr R r{D{{1, 2}}.a[2]}; // cf-fail
int main() { return 0; }
