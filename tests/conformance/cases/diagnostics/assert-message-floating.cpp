/* cf-test
purpose = "Reject a floating message length that cannot be a converted constant expression."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
years = [26]
*/
struct M {
  constexpr double size() { return 2.; }
  constexpr auto data() { return "no"; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
