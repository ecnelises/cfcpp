/* cf-test
purpose = "Parse the signed minimum and the largest unsigned result without signed overflow."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  return std::stoll("-9223372036854775808") == (-9223372036854775807LL - 1) &&
                 std::stoull("18446744073709551615") ==
                     18446744073709551615ULL &&
                 std::stoull("-1") == 18446744073709551615ULL
             ? 42
             : 1;
}
