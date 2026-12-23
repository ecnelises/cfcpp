/* cf-test
purpose = "Apply the fixed six-place rule to all three floating argument types before C++26."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
years = [20,23]
*/
#include <string>
int main() {
  return std::to_string(42.25) == "42.250000" &&
                 std::to_wstring(-0.0f) == L"-0.000000" &&
                 std::to_string(3.5L) == "3.500000"
             ? 42
             : 1;
}
