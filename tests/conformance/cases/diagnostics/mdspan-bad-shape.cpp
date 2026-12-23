/* cf-test
purpose = "A constant expression cannot supply a conflicting value for a static extent."
clauses = ["mdspan.extents.cons", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <mdspan>
constexpr std::extents<int, 2, 3> bad(2, 4); // cf-fail
