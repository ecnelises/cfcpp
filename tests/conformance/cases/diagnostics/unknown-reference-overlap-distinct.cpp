/* cf-test
purpose = "Reject comparing addresses of distinct unknown references even when their types could overlap inside an aggregate."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct Empty {};
constexpr bool cmp(const Empty &e, const int &x) { return static_cast<const void *>(&e) == static_cast<const void *>(&x); } // cf-fail
void check(const Empty &e, const int &x) {
  static_assert(cmp(e, x)); // cf-call
}
