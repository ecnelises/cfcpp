/* cf-test
purpose = "Distinguish a failed conversion from a value outside the range of int."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <stdexcept>
int main() {
  try {
    std::stoi("no");
    return 1;
  } catch (const std::invalid_argument &) {
  }
  try {
    std::stoi("-2147483649");
    return 2;
  } catch (const std::out_of_range &) {
    return 42;
  }
}
