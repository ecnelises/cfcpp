/* cf-test
purpose = "Require a converted constant length after a failed assertion."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
years = [26]
*/
struct M {
  int size() const;
  constexpr const char *data() const { return "x"; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
