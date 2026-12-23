/* cf-test
purpose = "Do not assume the unknown object is distinct from an enclosing local."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr bool compare(const int &a, const int &b) { return &a == &b; } // cf-fail
void g(int &x) {
  int y;
  static_assert(!compare(x, y)); // cf-call
}
