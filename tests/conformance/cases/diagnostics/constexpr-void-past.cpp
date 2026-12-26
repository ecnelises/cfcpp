/* cf-test
purpose = "A past-the-end pointer converted to void does not designate an object of the required type."
clauses = ["expr.const.core", "expr.static.cast"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
constexpr int data[] = {42};
constexpr const void *p = data + 1;
constexpr auto result = static_cast<const int *>(p); // cf-fail
