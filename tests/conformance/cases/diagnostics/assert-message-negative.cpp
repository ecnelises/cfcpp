/* cf-test
purpose = "Reject a negative message length."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
years = [26]
*/
struct M {
  constexpr int size() { return -1; }
  constexpr auto data() { return "no"; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
