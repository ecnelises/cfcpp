/* cf-test
purpose = "A reference field does not extend the lifetime of a temporary further."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct R {
  const int &ref;
};
constexpr const int &n = R{42}.ref; // cf-fail
int main() { return 42; }
