/* cf-test
purpose = "Reject a nonconstant argument to an escalated call operator."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int main() {
  auto f = [](int x) { return twice(x); };
  int n = 21;
  return f(n); // cf-fail
}
