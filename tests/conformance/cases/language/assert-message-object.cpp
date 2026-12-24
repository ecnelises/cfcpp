/* cf-test
purpose = "Accept a constant character sequence as the assertion message."
clauses = ["dcl.pre", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct Text {
  unsigned long n;
  const char *p;
  constexpr auto size() const { return n; }
  constexpr auto data() const { return p; }
};
static_assert(true, Text{3, "abc"});
int main() { return 42; }
