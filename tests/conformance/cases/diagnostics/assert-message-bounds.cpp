/* cf-test
purpose = "Reject a message extending past the array."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct Text {
  unsigned long n;
  const char *p;
  constexpr auto size() const { return n; }
  constexpr auto data() const { return p; }
};
static_assert(false, Text{10, "abc"}); // cf-fail
int main() { return 42; }
