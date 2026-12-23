/* cf-test
purpose = "A tuple with three elements cannot use the map presentation."
clauses = ["format.tuple", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>

#include <tuple>
auto s = std::format("{:m}", std::tuple{1, 2, 3}); // cf-fail
