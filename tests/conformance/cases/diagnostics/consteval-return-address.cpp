/* cf-test
purpose = "Prevent an immediate function from returning an immediate address to runtime code."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
consteval auto p() { return &twice; }
int main() {
  auto fp = p(); // cf-fail
  return fp(21);
}
