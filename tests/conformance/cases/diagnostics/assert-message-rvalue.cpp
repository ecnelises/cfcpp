/* cf-test
purpose = "Preserve the value category for both message accessors."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
struct M {
  constexpr auto size() && { return 4; }
  constexpr auto data() && { return "RVAL"; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
