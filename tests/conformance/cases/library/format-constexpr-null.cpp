/* cf-test
purpose = "The null pointer literal has a constexpr hexadecimal representation."
clauses = ["format.functions", "format.formatter.spec"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
static_assert(std::format("{}", nullptr) == "0x0");
int main() { return 42; }
