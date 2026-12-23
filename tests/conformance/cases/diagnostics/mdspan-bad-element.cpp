/* cf-test
purpose = "The view and its accessor must agree on the element type."
clauses = ["mdspan.mdspan.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [23, 26]
*/
#include <mdspan>
using E = std::extents<int, 2>;
using V = std::mdspan<int, E, std::layout_left, std::default_accessor<long>>;
V bad(nullptr, E{}); // cf-fail
