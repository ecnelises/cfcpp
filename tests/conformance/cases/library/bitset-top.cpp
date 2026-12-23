/* cf-test
purpose = "Preserve the top representable bit at the exact word boundary."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<64> b(~0ULL);
  b.flip(63);
  return b.count() == 63 && b.to_ullong() == 0x7fff'ffff'ffff'ffffULL &&
                 b.set(63).all()
             ? 42
             : 1;
}
