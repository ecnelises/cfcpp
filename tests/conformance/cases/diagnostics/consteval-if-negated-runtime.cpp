/* cf-test
purpose = "Check the first arm of a negated consteval if as runtime code."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int f(int i) {
  if !consteval {
    return twice(i); // cf-fail
  } else {
    return 42;
  }
}
