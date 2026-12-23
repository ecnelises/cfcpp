/* cf-test
purpose = "An aligned accessor cannot weaken its element alignment."
clauses = ["mdspan.accessor.aligned.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <mdspan>
std::aligned_accessor<int, 1> bad; // cf-fail
