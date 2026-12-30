/* cf-test
purpose = "Reject a constant reference into an expired argument of a reference-returning function."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct C {
  int n;
};
constexpr const C &id(const C &c) { return c; }
constexpr const int &v = id(C{42}).n; // cf-fail
int main() { return 42; }
