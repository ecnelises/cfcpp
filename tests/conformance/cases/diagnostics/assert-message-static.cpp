/* cf-test
purpose = "Allow static size and data member functions."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
struct M {
  static constexpr int size() { return 3; }
  static constexpr const char *data() { return "ABC"; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
