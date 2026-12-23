/* cf-test
purpose = "Reject floating overflow and a second leading sign with the corresponding exception types."
clauses = ["string.conversions"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <stdexcept>
int main() {
  try {
    std::stof("1e500");
    return 1;
  } catch (const std::out_of_range &) {
  }
  try {
    std::stod(L"+-2");
    return 2;
  } catch (const std::invalid_argument &) {
    return 42;
  }
}
