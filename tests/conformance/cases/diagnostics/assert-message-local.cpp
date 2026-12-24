/* cf-test
purpose = "Read a local constexpr message object."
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
int main() {
  constexpr Text t{4, "note"};
  static_assert(false, t); // cf-fail
  return 42;
}
