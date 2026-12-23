/* cf-test
purpose = "Throw overflow_error if a set bit lies beyond unsigned long long."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  std::bitset<65> b;
  b.set(64);
  try {
    b.to_ullong();
  } catch (const std::overflow_error &) {
    return 42;
  }
  return 1;
}
