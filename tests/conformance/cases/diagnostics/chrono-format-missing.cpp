/* cf-test
purpose = "A duration has no weekday."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:%A}", 42ms); // cf-fail
