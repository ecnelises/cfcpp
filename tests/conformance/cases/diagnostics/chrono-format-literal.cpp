/* cf-test
purpose = "A chrono specification must begin with a conversion."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:at %H}", 4h); // cf-fail
