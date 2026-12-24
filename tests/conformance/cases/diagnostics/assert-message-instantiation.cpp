/* cf-test
purpose = "Report a generated message in a template instantiation."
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
template <int N> struct C {
  static_assert(N > 0, Text{7, "missing?"}); // cf-fail
};
C<0> c;
int main() { return 42; }
