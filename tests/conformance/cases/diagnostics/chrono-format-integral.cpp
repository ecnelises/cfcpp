/* cf-test
purpose = "An integral duration does not accept a precision."
clauses = ["time.format"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <chrono>
#include <format>
using namespace std::chrono;
auto s = std::format("{:.4%S}", 3s); // cf-fail
