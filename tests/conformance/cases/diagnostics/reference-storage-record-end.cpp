/* cf-test
purpose = "Reject binding a constant reference to a nonexistent class array element."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct R {
  int n;
};
constexpr R a[] = {{1}, {42}};
constexpr const auto &r = a[2]; // cf-fail
int main() { return 0; }
