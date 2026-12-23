/* cf-test
purpose = "Reject implicit decay of an immediate function into an automatic pointer."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
int main() {
  auto p = twice; // cf-fail
  return p(21);
}
