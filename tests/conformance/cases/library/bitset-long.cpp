/* cf-test
purpose = "Check the destination width of unsigned long under LP64 and LLP64."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
#include <stdexcept>
int main() {
  std::bitset<64> b(1ULL << 32);
  try {
    auto n = b.to_ulong();
    return sizeof(unsigned long) == 8 && n == (1ULL << 32) ? 42 : 1;
  } catch (const std::overflow_error &) {
    return sizeof(unsigned long) == 4 ? 42 : 2;
  }
}
