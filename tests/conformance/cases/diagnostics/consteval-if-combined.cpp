/* cf-test
purpose = "Reject mixing the two distinct constexpr and consteval if syntaxes."
clauses = ["stmt.if"]
mode = "diagnose"
code = "E.if.consteval"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int f(int i) {
  if constexpr
    consteval { return i; } // cf-fail
  return 0;
}
