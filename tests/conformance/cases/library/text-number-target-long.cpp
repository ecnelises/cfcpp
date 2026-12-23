/* cf-test
purpose = "Check the conversion against the target width of long."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <stdexcept>
int main() {
  try {
    auto n = std::stol("4294967296");
    return sizeof(long) == 8 && n == 4294967296LL ? 42 : 1;
  } catch (const std::out_of_range &) {
    return sizeof(long) == 4 ? 42 : 2;
  }
}
