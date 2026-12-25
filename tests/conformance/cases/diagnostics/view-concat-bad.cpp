/* cf-test
purpose = "Reject incompatible element types without a common reference."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
struct A {};
struct B {};
A a[1];
B b[1];
auto v = std::views::concat(a, b); // cf-fail
