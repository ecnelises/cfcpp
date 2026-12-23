/* cf-test
purpose = "Format zero, signed and unsigned extremal integers into both character widths."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  return std::to_string(-42) == "-42" && std::to_wstring(0UL) == L"0" &&
                 std::to_string(18446744073709551615ULL) ==
                     "18446744073709551615" &&
                 std::to_wstring(-9223372036854775807LL - 1) ==
                     L"-9223372036854775808"
             ? 42
             : 1;
}
