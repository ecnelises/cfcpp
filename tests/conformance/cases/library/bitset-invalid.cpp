/* cf-test
purpose = "Reject a digit outside the conversion alphabet."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  try {
    std::bitset<5> b("10x");
  } catch (const std::invalid_argument &) {
    return 42;
  }
  return 1;
}
