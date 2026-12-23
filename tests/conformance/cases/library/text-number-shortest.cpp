/* cf-test
purpose = "Use the default formatting representation for floating to_string and to_wstring since C++26."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string>
int main() {
  return std::to_string(42.25) == "42.25" && std::to_wstring(-0.0f) == L"-0" &&
                 std::to_string(3.5L) == "3.5" && std::to_string(0.1f) == "0.1"
             ? 42
             : 1;
}
