/* cf-test
purpose = "A function parameter is not a constant splice operand"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
using I = decltype(^^::);
consteval int f(I r) {
  return [:r:]; // cf-fail
}
