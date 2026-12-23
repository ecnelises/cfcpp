/* cf-test
purpose = "Check immediate function addresses even in discarded-value expressions."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
int main() {
  &twice; // cf-fail
  return 42;
}
