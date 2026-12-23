/* cf-test
purpose = "A local time without a wrapper has no abbreviation."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:%Z}", local_days{}); // cf-fail
