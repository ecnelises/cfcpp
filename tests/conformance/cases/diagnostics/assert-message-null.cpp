/* cf-test
purpose = "Diagnose a null pointer for a nonempty assertion message."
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
static_assert(false, Text{2, nullptr}); // cf-fail
int main() { return 42; }
