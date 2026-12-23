/* cf-test
purpose = "Reject the initial string position even if the count is zero."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  try {
    std::bitset<3> b(std::string("101"), 4, 0);
  } catch (const std::out_of_range &) {
    return 42;
  }
  return 1;
}
