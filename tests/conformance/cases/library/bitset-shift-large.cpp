/* cf-test
purpose = "Shifts by at least the width clear every bit."
clauses = ["bitset.members"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
int main() {
  std::bitset<64> b;
  b.set();
  return (b << 64).none() && (b >> 65).none() &&
                 (b << static_cast<std::size_t>(-1)).none() && b.all()
             ? 42
             : 1;
}
