/* cf-test
purpose = "Read a constant character array from a named message."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
struct M {
  char b[3];
  constexpr auto size() const { return 3; }
  constexpr const char *data() const { return b; }
};
constexpr M m{'x', 'y', 'z'};
static_assert(false, m); // cf-fail
int main() { return 42; }
