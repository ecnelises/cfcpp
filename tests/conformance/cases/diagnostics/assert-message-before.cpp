/* cf-test
purpose = "Require C++26 for a user-generated assertion message."
clauses = ["dcl.pre"]
mode = "diagnose"
code = "E.string.unevaluated"
years = [20, 23]
*/
struct Text {
  unsigned long n;
  const char *p;
  constexpr auto size() const { return n; }
  constexpr auto data() const { return p; }
};
static_assert(true, Text{3, "abc"}); // cf-fail
int main() { return 42; }
