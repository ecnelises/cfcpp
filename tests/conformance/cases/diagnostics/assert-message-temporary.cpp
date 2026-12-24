/* cf-test
purpose = "Read an unterminated array before destroying the message."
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
static_assert(false, M{'a', 'b', 'c'}); // cf-fail
int main() { return 42; }
