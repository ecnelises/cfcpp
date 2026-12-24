/* cf-test
purpose = "Discard a message in a successful dependent assertion."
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
template <int N> struct C {
  static_assert(N > 0, Text{7, "missing?"});
};
C<1> c;
int main() { return 42; }
