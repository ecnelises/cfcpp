/* cf-test
purpose = "An ordinary local const floating object cannot supply the value for a nested static assertion."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
void check() {
  const double value = 42.0;
  static_assert(value == 42.0); // cf-fail
}
