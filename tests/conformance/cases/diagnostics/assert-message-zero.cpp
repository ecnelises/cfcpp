/* cf-test
purpose = "Retain embedded null characters in the diagnostic."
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
static_assert(false, Text{4, "a\0bc"}); // cf-fail
int main() { return 42; }
