/* cf-test
purpose = "Permit a constexpr floating value, a constexpr pointer, and an object whose lifetime starts during evaluation."
clauses = ["expr.const"]
mode = "constexpr"
*/
constexpr double value = 40.0;
constexpr const double *p = &value;
constexpr int f() {
  const double extra = 2.0;
  return int(*p + extra);
}
static_assert(f() == 42);
