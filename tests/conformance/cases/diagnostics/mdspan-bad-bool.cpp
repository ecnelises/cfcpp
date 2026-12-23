/* cf-test
purpose = "An extents index must be a signed or unsigned integer type."
clauses = ["mdspan.extents.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [23, 26]
*/
#include <mdspan>
std::extents<bool, 1> bad; // cf-fail
