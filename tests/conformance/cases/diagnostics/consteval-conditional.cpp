/* cf-test
purpose = "Check potentially evaluated immediate invocations in both arms."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int twice(int i) { return i * 2; }
int main() {
  int n = 21;
  return true ? 42 : twice(n); // cf-fail
}
