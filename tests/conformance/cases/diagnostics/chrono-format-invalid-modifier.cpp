/* cf-test
purpose = "The E modifier cannot change a day of the month."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:%Ed}", day(7)); // cf-fail
