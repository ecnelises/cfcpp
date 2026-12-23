/* cf-test
purpose = "Static bounds must be representable by the chosen index type."
clauses = ["mdspan.extents.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [23, 26]
*/
#include <mdspan>
std::extents<signed char, 128> bad; // cf-fail
