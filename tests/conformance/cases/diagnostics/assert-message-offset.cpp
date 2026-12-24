/* cf-test
purpose = "Start a message within the character array."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
struct Text {
  unsigned long n;
  const char *p;
  constexpr auto size() const { return n; }
  constexpr auto data() const { return p; }
};
static_assert(false, Text{3, "prefixxyz" + 6}); // cf-fail
int main() { return 42; }
