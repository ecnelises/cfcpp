/* cf-test
purpose = "Even discarded digits of the effective string must be valid."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  try {
    std::bitset<3> b(std::string("101x"));
  } catch (const std::invalid_argument &) {
    return 42;
  }
  return 1;
}
