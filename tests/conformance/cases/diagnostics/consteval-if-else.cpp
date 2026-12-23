/* cf-test
purpose = "Check immediate invocations in the runtime arm of a consteval if."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
constexpr int f(int i) {
  if consteval {
    return twice(i);
  } else {
    return twice(i); // cf-fail
  }
}
