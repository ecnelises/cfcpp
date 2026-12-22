/* cf-test
purpose = "A dynamic allocation cannot escape this constant initializer."
clauses = ["expr.const","expr.new"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int* p = new int(4); // cf-fail
