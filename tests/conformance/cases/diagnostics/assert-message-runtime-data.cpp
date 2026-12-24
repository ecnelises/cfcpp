/* cf-test
purpose = "Require a constant data accessor after a failed assertion."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct M {
  constexpr int size() const { return 2; }
  const char *data() const;
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
