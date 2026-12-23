/* cf-test
purpose = "All checked operations reject the first position of an empty bitset."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  std::bitset<0> b;
  int n = 0;
  try {
    b.test(0);
  } catch (const std::out_of_range &) {
    ++n;
  }
  try {
    b.reset(0);
  } catch (const std::out_of_range &) {
    ++n;
  }
  try {
    b.flip(0);
  } catch (const std::out_of_range &) {
    ++n;
  }
  try {
    b.set(0);
  } catch (const std::out_of_range &) {
    ++n;
  }
  return n == 4 ? 42 : 1;
}
