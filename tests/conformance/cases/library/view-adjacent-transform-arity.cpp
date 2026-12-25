/* cf-test
purpose = "The projection has to accept one argument for each element of a window."
clauses = ["range.adjacent.transform.view", "range.adjacent.transform.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int a[]{1}; auto z = std::views::pairwise_transform(a, [](int n) {return n;}); // cf-fail
