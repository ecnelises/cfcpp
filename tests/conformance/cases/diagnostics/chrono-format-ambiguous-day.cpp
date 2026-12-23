/* cf-test
purpose = "A month without a year cannot always determine the last day."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:%d}", February / last); // cf-fail
