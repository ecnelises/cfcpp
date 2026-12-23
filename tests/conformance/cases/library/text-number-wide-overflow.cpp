/* cf-test
purpose = "Reject an unsigned wide input whose value is one greater than the largest unsigned long long."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <stdexcept>
int main() {
  try {
    std::stoull(L"18446744073709551616");
  } catch (const std::out_of_range &) {
    return 42;
  }
  return 1;
}
