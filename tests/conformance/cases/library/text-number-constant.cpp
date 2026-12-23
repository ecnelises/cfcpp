/* cf-test
purpose = "Construct integral decimal strings during constant evaluation."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string>
static_assert(std::to_string(42) == "42");
static_assert(std::to_wstring(18446744073709551615ULL) ==
              L"18446744073709551615");
int main() { return 42; }
